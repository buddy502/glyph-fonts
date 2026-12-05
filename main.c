/*
    If you want to follow along, make sure read the Digitizing Letterforms section before continuing.

    Defined in the Font Table section
    TrueType font table: 
        Tag	    Table
        'cmap'	character to glyph mapping
        'glyf'	glyph data
        'head'	font header
        'hhea'	horizontal header
        'hmtx'	horizontal metrics
        'loca'	index to location
        'maxp'	maximum profile
        'name'	naming
        'post'	PostScript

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

    YAAAY, now we can start implementing a TrueType font in C :).

    Now im gonna be honest, this isn't easy for me, honestly have no idea what I'm doing. AI and the
    internet is going to be my best friend for this project lol.
*/

#include "test/atlas_test.h"

#include <wchar.h>
#include <locale.h>

int main(void) {
    setlocale(LC_ALL, "");
    wchar_t ch = 0x0C9A;
    wprintf(L"%lc\n", ch);

    test_getCodePoint();
    return 0;
}
