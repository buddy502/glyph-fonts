#include "glyph_fonts/utils.h"
#include "glyph_fonts/atlas.h"

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

void log_at(const char *file, int line, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    fprintf(stderr, "%d, %s\n", line, file);
    vfprintf(stderr, fmt, args);
    fputc('\n', stderr);
    va_end(args);
}

uint32_t read_u32(const unsigned char *p) {
    return ((uint32_t)p[0] << 24) |
           ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8)  |
           ((uint32_t)p[3]);
}

uint16_t read_u16(const unsigned char *p) {
    return ((uint16_t)p[0] << 8) | p[1];
}

int16_t read_i16(const unsigned char *p) {
    return (int16_t)read_u16(p);
}

int32_t read_i32(const unsigned char *p) {
    return (int32_t)read_u32(p);
}


unsigned char* read_font_file(const char* font_file, const char* mode) {
    FILE *file = fopen(font_file, mode);

    if (!file) {
        perror("fopen");
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    rewind(file);

    unsigned char* font = malloc(fileSize);

    if (!font) {
        perror("malloc");
        fclose(file);
        return NULL;
    }

    if (fread(font, 1, fileSize, file) != (size_t)fileSize) {
        perror("fread");
        free(font);
        fclose(file);
        return NULL;
    }

    fclose(file);

    return font;
}

// Search through the given font file and go to that table.
const unsigned char* seek_table(const unsigned char* font, const unsigned char* table) {
    uint16_t numTables = read_u16(font + 4);

    for (int i = 0; i < numTables; ++i) {
        const unsigned char* entry = font + 12 + (i * 16);
        // We know the table is an array of 4 uint8's, therefore, if we check for the full 4
        // byte array, we could check if they're equal
        if (memcmp(entry, table, 4) == 0) {
            return entry;
        }
    }
    // Handle table not existing
    fprintf(stderr, "ERR in function 'seek_table', Failed to find table in font file, file: %s, line: %d\n", __FILE__, __LINE__);
    return NULL;
}

/*
    Each 'cmap' subtable is in one of nine currently available formats. These are format 0,
    format 2, format 4, format 6, format 8, format 10, format 12, format 13,
    and format 14 described in the next section.

    The Macintosh standard character to glyph mapping is supported by format 0.
    Format 2 supports a mixed 8/16 bit mapping useful for Japanese, Chinese and Korean.
    Format 4 is used for 16 bit mappings. Format 6 is used for dense 16 bit mappings.

    Formats 8, 10, and 12, 13, and 14 are used for mixed 16/32-bit and pure 32-bit mappings.
    This supports text encoded with surrogates in Unicode 2.0 and later.
*/

static const unsigned char* find_table_data(const unsigned char *font, const char *tag) {
    if (font == NULL) return NULL;
    const unsigned char *entry = seek_table(font, (const unsigned char *)tag);
    if (entry == NULL) return NULL;
    return font + read_u32(entry + 8);  // offset field is 8 bytes into the entry
}

// Generate all the table functions
// Returns a pointer to the tables data from offset field
#define X(fn, tag) \
    const unsigned char* find_##fn(const unsigned char *font) { return find_table_data(font, tag); }
FONT_TABLE_LIST(X)
#undef X

// Return the format the TTF file uses.
uint16_t get_cmap_format(const unsigned char* font) {
    if (!font) return -1;
    const unsigned char* cmap_head = find_cmap(font);
    uint16_t format = read_u16(cmap_head + 28);     // header 12 + EncodingRecord 16

    return format;
}

// codepoint holds up to 4 bytes
// return a string from the codepoint
unsigned char *hex_from_codepoint(long codepoint) {
    if (codepoint < 0 || codepoint > 0x10FFFF ||
        (codepoint >= 0xD800 && codepoint <= 0xDFFF)) {
        return NULL;   // out of range or surrogate
    }

    unsigned char *out = malloc(5);   // max 4 bytes + terminator
    if (!out) return NULL;

    if (codepoint <= 0x7F) {
        out[0] = (unsigned char)codepoint;
        out[1] = '\0';
    } else if (codepoint <= 0x7FF) {
        out[0] = 0xC0 | (codepoint >> 6);
        out[1] = 0x80 | (codepoint & 0x3F);
        out[2] = '\0';
    } else if (codepoint <= 0xFFFF) {
        out[0] = 0xE0 | (codepoint >> 12);
        out[1] = 0x80 | ((codepoint >> 6) & 0x3F);
        out[2] = 0x80 | (codepoint & 0x3F);
        out[3] = '\0';
    } else {
        out[0] = 0xF0 | (codepoint >> 18);
        out[1] = 0x80 | ((codepoint >> 12) & 0x3F);
        out[2] = 0x80 | ((codepoint >> 6) & 0x3F);
        out[3] = 0x80 | (codepoint & 0x3F);
        out[4] = '\0';
    }
    return out;
}

// Possibly Deprecated
//const unsigned char* find_subtable(const unsigned char* font, int bitvalue) {
//}

/**********************
    Format Functions
**********************/
// Functions could return bool if codepoint is invalid so it doesn't write the glyph.

void cmap_format_0(const unsigned char* location, long codepoint) {
    const unsigned char* glyph_index = location + 6;
    if (codepoint < 255) {
        printf("glyph index is: [U+%04X]\n", glyph_index[codepoint]);
    } else {
        printf("Codepoint is greater than uint8_t\n");
    }
}

inline bool flag_bit_is_set(uint8_t value, int bitindex) {
    return ((value >> bitindex) & 1) == 1;
}

/*
    Simple Character glyph is read as:

    Bit	Name	        Meaning
    0	On curve	    1 = on curve, 0 = off curve
    1	X short	        1 = X is 1 byte, else 2
    2	Y short	        1 = Y is 1 byte, else 2
    3	Repeat	        Next byte = extra repeats
    4	X same/sign	    If bit 1 = 1: 1 = positive, 0 = negative. If bit 1 = 0: 1 = same X, 0 = 2-byte signed
    5	Y same/sign	    Same as bit 4, using bit 2 and Y
    6	Overlap	        Contours may overlap (reserved in older specs)
    7	Reserved	    0
*/

// Use the glyhph contour indicies and find coordinates X and Y on the glyph
void read_glyph_coordinates(const unsigned char* font, int16_t point) {
    const unsigned char* glyf = find_glyf(font);
    // x-vector & y-vector coordinates
    int16_t numOfContours = (int16_t)read_u16(glyf);
    for (int16_t i = 0; i < numOfContours; ++i) {
    }
}

void read_simple_glyph(const unsigned char* font, unsigned char* text) {
    const unsigned char* glyf = find_glyf(font);

    /*
       read # of contours
       If the number of contours is greater than or equal to zero, this is a simple glyph.
       If negative, this is a composite glyph — the value -1 should be used for composite glyphs.
    */
    int16_t numOfContours = (int16_t)read_u16(glyf);
    uint16_t *endPtsOfContours = NULL;

    if (numOfContours > 0) {
        endPtsOfContours = malloc((size_t)numOfContours * sizeof *endPtsOfContours);
        if (endPtsOfContours != NULL) {
            for (int16_t i = 0; i < numOfContours; ++i) {
                // 2 bytes per entry
                endPtsOfContours[i] = read_u16(glyf + 10 + 2 * i);
                printf("%d\n", endPtsOfContours[i]);
            }
        }
    }

    printf("%d\n", numOfContours);

    free(endPtsOfContours);

    // if # of contours == -1, read a composite glyph
    if (numOfContours == -1) {
        UNIMPLEMENTED("Read composite glyph");
        read_composite_glyph();
    }
}

void read_composite_glyph() {
}
