#include "headers/utils/utils.h"
#include "headers/atlas/atlas.h"

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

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

const unsigned char* find_subtable(const unsigned char* font, int bitvalue) {
}
