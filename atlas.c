/*
    If you want to follow along, make sure read the Digitizing Letterforms section before continuing.

    Each TrueType is created as a set of points shaping a parabolic curve.
    Types of curves:
        p(t) = (1-t)2p0 + 2t(1-t)p1 + t2p2  Where t ranges from 0 to 1, 3 control points
        5 control point curve where 3 points are tangent, point 2 AT curve tangent isn't required

    Contours:
        Spaces that show distinct shapes in each letter, e.g. 'B' has 2 distinct shapes inside its body.
        ' '(space) would have no contours since its body has no visible manifestation.

    Contour direction:
        Used to determine which part of the letter is painted black and white. The first contour
        is point 0. Subsequent contours use the next empty point, e.g. cont 1 (0-3), cont 2 (4-8).

    Intersecting Contours:
        In the case of letters like 'Q' there is something called the non-zero winding rule.
        It determines which areas are filled with black, black areas stay black if over other black areas.

    Compound Glyphs:
        Characters like "á, é, í, ó, ú, ü, ñ". These glyphs combine 2 different glyphs to create one
        new compound glyph. There can be more than 2 compunds in a single glyph.

    Compound Glyph Placement:
        To aid in the placement of the compounded glyphs, an offset must be provided from the first
        glyph. A glyph can be scaled individually when creating a compound glyph. For example, '½'
        will have the digits scaled to a smaller degree. They can be rotated, scaled, & shifted.

    Master Grid:
        The points that make up the glyph outline are placed on a 2-dimensional grid. The grid origin
        is set to (0,0) and each point must be within the finite range of -16384 through +16383 font-units.

        em is the unit of measurement where em defined in the font file. The higher the granularity, the
        better the subtlety of the letter.

        At 12 pt with 2048 units per em, one font unit is 12 / 2048, or about 0.00586 pt

    Placing Glyphs on the Grid:
        The coordinates used for the glyph also determine the placement of the following glyphs.

        A common convention is to place the glyph origin so that the value of the left edge of
            the glyph will equal the left side bearing.

        Example of a glyph defined in a 2D plane.
        lsb (left edge of glyph), rsb (right edge of glyph), y (center of x-axis, or at lsb), x (bottom)

        For a non-roman font like kanji, it's best to center the font within the advance width for
        aesthetic and symmetrical purposes.

        In certain cases the font manufacturer may decide to have characters extend outside the em.

    How many points are necessary?
        Apparently you just figure it out by trial and error to find just the right amount.

    Where should points be located?
        The points should be located on the extrema. It's important to put points on inflection points
        where the point is an off-curve point, like the top of 'A' for example.

    This is enough to actually understand how fonts are created. The other sections describe how the
    TrueType font works in chapter such as, font engine, instruction set, Font Tables, Instruction Set Summary
    Glyph Mappings, Converting Outlines, Font Feature Registry. 

    We will be implementing the section Instructing Fonts. this section describes how to implement a font
    given the parameters described in the Digitizing Letterforms section. This section describes the
    legibility at low resolution and different sizes.

    Now im gonna be honest, this isn't easy for me, honestly have no idea what I'm doing. AI and the
    internet is going to be my best friend for this project lol.
*/

/*
    Pre render font before usage.

    Scaling Formula:
        pixels = font_units * ppem / unitsPerEm

    Header (Every glyph has them):
        xMin, yMin, xMax, yMax (character len), & NumberOfContours (0-n) means glyph, -1 means compound glyph,
        advance width, advance height, origin (next origin is end of advance width), 

        UnitsPerEm (variable that sets the number of units per glyph)

    Glyph data:
        endPtsOfContours[]

    flags[]: one flag per point. Its bits say:
        whether the point is on-curve or off-curve (a curve control point)
        whether the x and y deltas are stored as 1 byte or 2 bytes
        whether the x or y delta is the same as the previous point (or, for short deltas, its sign)
        whether the flag repeats for the following points
        whether the contours overlap (a rendering hint)

    Compound Glyphs:
        flags: control how the entry is read:
            whether the arguments are 1 or 2 bytes
            whether the arguments are x/y offsets or point numbers to match up
            whether to round the offset to the pixel grid
            which kind of transform follows
            whether more components follow
            whether the glyph has instructions
            whether to use this component's metrics for the whole glyph
            whether the offset is scaled or unscaled by the component's transform
        glyphIndex: which glyph is used as the component.
        Transform (optional): a single scale, separate x and y scales, or a 2x2 matrix.
        Instructions (optional): hinting that applies to the whole compound glyph, after the last component.

        argument1, argument2: the offset (x, y), or the two point numbers to align.
        In our case, y-axis will be at origin.
*/
/*
    Currently, my idea is to use hex values in w_char to represent the characters in the font codepoint.

    Definition of Codepoint: In Unicode, a code point is written as U+XXXX where XXXX is a hexadecimal number.
        For example, the capital letter A has code point U+0041

    Purpose: The code point identifies the character in the Unicode codespace.
        It is independent of how the character is stored (UTF‑8, UTF‑16, UTF‑32) or how it is drawn on screen
*/

/*  
    Determine the unicode code point of a char. Used for getting the logical identity of the glyph.
    TrueType uses unicode to locate the characters in the font. 

    utf-8(1-4 bytes), utf-16(2-4 bytes), utf-32(4 bytes) : long = 4 bytes minumum which is required

    The surrogate range from U+D800 to U+DFFF is excluded from valid utf-8, validate on utf-16 to utf-32
*/

/*
    * Core tables (required):

        head: global font header: version, units per em (commonly 1000 or 2048), bounding box,
            creation/modification dates, and the index-to-location format flag.
        maxp: maximum profile: glyph count and memory limits for the rasterizer.
        hhea / hmtx: horizontal layout metrics: ascender, descender, line gap,
            and per-glyph advance width and left side bearing.
        cmap: character map: translates character codes (Unicode, legacy encodings) into glyph indices.
            This is how text becomes glyphs.
        loca / glyf: the outlines. glyf stores each glyph's shape as contours of quadratic Bézier curves
            (on-curve and off-curve points), or as composites that reference other glyphs
            (an accented letter built from a base letter plus an accent).
            loca is the index giving each glyph's offset into glyf.
        name: human-readable strings: family name, style, copyright, license, designer, version.
        post: PostScript-related data: glyph names and italic angle, underline position.
        OS/2: weight class, width class, Unicode range coverage, typographic metrics, embedding permissions.

    * Hinting tables (optional, rendering quality):

        cvt , fpgm, prep: bytecode instructions and control values that snap outlines to the pixel grid at
            small sizes.
        gasp: tells the rasterizer when to use grid-fitting or smoothing.

    * Layout and typographic features (optional)

        kern: pair kerning (older style), or GPOS / GSUB (OpenType layout) for kerning, ligatures, alternates,
            and script-specific shaping.
        GDEF: glyph classifications used by layout tables.

    * Other optional tables:

        fvar, gvar, avar: variable font axes and variations (weight, width, and so on).
        vhea / vmtx: vertical layout metrics.
        sbix, CBDT/CBLC, COLR/CPAL: bitmap or color glyphs (emoji).
        DSIG: digital signature.
*/


/*
    Every ttf is written with these headers, write a function to decode them. For right now, we know
    that cmap turns unicode into glyphs.
*/

#include "headers/atlas/atlas.h"
#include "headers/utils/utils.h"

#include <stdio.h>

uint32_t read_u32(const unsigned char *p) {
    return ((uint32_t)p[0] << 24) |
           ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8)  |
           ((uint32_t)p[3]);
}

uint16_t read_u16(const unsigned char *p) {
    return ((uint16_t)p[0] << 8) | p[1];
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
void find_cmap(const unsigned char *font) {
    uint16_t numTables = read_u16(font + 4);

    const unsigned char cmap_name[] = "cmap";
    unsigned char const* cmap_table = seek_table(font, cmap_name);

    uint32_t first_offset = read_u32(cmap_table + 8);
    printf("first cmap offset: %u\n", first_offset);

    for (int i = 0; i < numTables; i++) {
        const unsigned char *entry = font + 12 + (i * 16);

        // find character cmap in ascii for header
        if (entry[0] == 'c' &&
            entry[1] == 'm' &&
            entry[2] == 'a' &&
            entry[3] == 'p') {

            uint32_t offset = read_u32(entry + 8);
            printf("cmap offset: %u\n", offset);

            const unsigned char *cmap = font + offset;

            uint16_t numSubtables = read_u16(cmap + 2);

            for (int i = 0; i < numSubtables; ++i) {
                // each encoding record is 8 bytes, offset is 4 because of version + subtables
                const unsigned char *record = cmap + 4 + i * 8;

                uint32_t subtableOffset = read_u32(record + 4);
                const unsigned char *subtable = cmap + subtableOffset;
                uint16_t format = read_u16(subtable);

                printf("Format: %u\n\n", format);
            }

            return;
        }
    }

    printf("cmap not found\n");
}

// Find the format the font is using, then
// Insert Unicode character into CMAP
void insert_into_cmap(unsigned char* font) {
    uint16_t numTables = read_u16(font + 4);

    for (size_t i = 0; i < numTables; ++i) {
        const unsigned char* entry = font + 12 + (i * 16);

        if (entry[0] == 'c' &&
            entry[1] == 'm' &&
            entry[2] == 'a' &&
            entry[3] == 'p') {

            uint32_t offset = read_u32(entry + 8);

            const unsigned char *cmap = font + offset;

            uint16_t numSubtables = read_u16(cmap + 2);

            for (size_t i = 0; i < numSubtables; ++i) {
                const unsigned char *record = cmap + 4 + i * 8;

                // read format in case of different fonts
                uint16_t format = read_u16(record);
                printf("Format: %u\n", format);
            }
        }
    }
}

/*
   First code point | Last code point |	Byte 1 |    Byte 2 |    Byte 3 |    Byte 4
        U+0000	        U+007F	        0yyyzzzz	
        U+0080	        U+07FF	        110xxxyy	10yyzzzz	
        U+0800	        U+FFFF	        1110wwww	10xxxxyy	10yyzzzz	
        U+010000	    U+10FFFF	    11110uvv	10vvwwww	10xxxxyy	10yyzzzz

    Use bitmask to check for byte count.
*/

/*
    omg, I just realized that I needed help, so I went to look up the function, and it looks like I copied it
    from geeksforgeeks. I didn't, trust me bro :)
*/

long getCodePoint(const unsigned char *str, size_t len, int index, CodePointCursor *cursor) {
    const unsigned char *p = str;
    int pos = 0;
    if (cursor && cursor->base == str && cursor->pos <= index) {
        p = cursor->ptr;
        pos = cursor->pos;
    }

    while (*str) {
        // don't abbreviate codepoint 😭
        unsigned long codepoint;
        uint8_t bytes;

        if ((*str & 0x80) == 0) {
            codepoint = *str;
            bytes = 1;
        } else if ((*str & 0xE0) == 0xC0) {
            codepoint = *str & 0x1F;
            bytes = 2;
        } else if ((*str & 0xF0) == 0xE0) {
            codepoint = *str & 0x0F;
            bytes = 3;
        } else if ((*str & 0xF8) == 0xF0) {
            codepoint = *str & 0x07;
            bytes = 4;
        } else {
            return -1;
        }

        for (int i = 1; i < bytes; ++i){
            if (str[i] == '\0') {

            }
            if ((str[i] & 0xC0) != 0x80)
                return -1;

            codepoint = (codepoint << 6) | (str[i] & 0x3F);
        }

        if ((bytes == 3 && codepoint < 0x800) ||
                (bytes == 4 && codepoint < 0x10000) ||
                (codepoint >= 0xD800 && codepoint <= 0xDFFF) ||
                codepoint > 0x10FFFF)
            return -1;

        if (pos == index) {
            if (cursor)
                cursor->base = str; cursor->ptr = p; cursor->pos = pos;

            return codepoint;
        }

        str += bytes;
        pos++;
    }

    return -1;
}
