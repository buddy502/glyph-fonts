#ifndef UTILS_H
#define UTILS_H

#include <windows.h> // Main Windows API header

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdarg.h>

typedef struct {
    int16_t x, y;
    uint8_t flag;    // reused and resized on each call, same as docs
} GlyphPoint;

typedef struct {
    GlyphPoint *points;
    uint16_t *endPtsOfContours;  // index of the last point in each contour
    size_t numPoints;
    int16_t numOfContours;
} GlyphData;

void log_file_line();
#define TODO(...) log_at(__FILE__, __LINE__, "TODO: " __VA_ARGS__)
#define UNIMPLEMENTED(...) log_at(__FILE__, __LINE__, __VA_ARGS__)

uint16_t read_u16(const unsigned char *p);
uint32_t read_u32(const unsigned char *p);

int16_t read_i16(const unsigned char *p);
int32_t read_i32(const unsigned char *p);

#define FONT_TABLE_LIST(X) \
    /* required */ \
    X(cmap, "cmap") X(head, "head") X(hhea, "hhea") X(hmtx, "hmtx") \
    X(maxp, "maxp") X(name, "name") X(os2, "OS/2") X(post, "post") \
    /* TrueType outlines */ \
    X(cvt, "cvt ") X(fpgm, "fpgm") X(glyf, "glyf") X(loca, "loca") \
    X(prep, "prep") X(gasp, "gasp") \
    /* CFF outlines, SVG */ \
    X(cff, "CFF ") X(cff2, "CFF2") X(vorg, "VORG") X(svg, "SVG ") \
    /* bitmaps */ \
    X(ebdt, "EBDT") X(eblc, "EBLC") X(ebsc, "EBSC") \
    X(cbdt, "CBDT") X(cblc, "CBLC") X(sbix, "sbix") \
    /* advanced typography */ \
    X(base, "BASE") X(gdef, "GDEF") X(gpos, "GPOS") X(gsub, "GSUB") \
    X(jstf, "JSTF") X(math, "MATH") \
    /* variations */ \
    X(avar, "avar") X(cvar, "cvar") X(fvar, "fvar") X(gvar, "gvar") \
    X(hvar, "HVAR") X(mvar, "MVAR") X(stat, "STAT") X(vvar, "VVAR") \
    /* color */ \
    X(colr, "COLR") X(cpal, "CPAL") \
    /* other */ \
    X(dsig, "DSIG") X(hdmx, "hdmx") X(kern, "kern") X(ltsh, "LTSH") \
    X(merg, "MERG") X(meta, "meta") X(pclt, "PCLT") X(vdmx, "VDMX") \
    X(vhea, "vhea") X(vmtx, "vmtx")

// Declares tables, each returns a pointer to the table's data, or NULL
#define X(fn, tag) const unsigned char* find_##fn(const unsigned char *font);
FONT_TABLE_LIST(X)
#undef X

unsigned char* read_font_file(const char* font_file, const char* mode);

const unsigned char* seek_table(const unsigned char* font, const unsigned char* table);
uint16_t get_cmap_format(const unsigned char* font);
const unsigned char* find_subtable(const unsigned char* font, int bitvalue);

unsigned char* hex_from_codepoint(long codepoint);
int char_from_hex(char c);
int str_from_hex();

// Check if the bit is 0 or not in a byte
static inline bool flag_bit_is_set(uint8_t value, int bitindex);

/**********************
    Format Functions
**********************/

/*
    Define formats, used for deciding how to modify glyphs and bytes
*/
void cmap_format_0(const unsigned char* location, long codepoint);
//void cmap_format_4(const unsigned char* location, long codepoint);


void read_simple_glyph(const unsigned char* font, GlyphData* g);
static void read_glyph_coordinates(const unsigned char* p, GlyphData* g);
void read_composite_glyph();

void show_glyph_textures(HDC hdc, const unsigned char* font, GlyphData* glyphdata);

void free_glyph_data(GlyphData* g);

#endif
