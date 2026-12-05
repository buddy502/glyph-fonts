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
#include <stdint.h>

long getCodePoint(const unsigned char *str, int index) {
    // idk why people use int so much when there's a max of like 10 digits.
    uint8_t pos = 0;

    while (*str) {
        unsigned long *codepoint;
        uint8_t bytes;

        if (pos == index) {
        }
        pos++;
    }
}
