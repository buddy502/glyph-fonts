/*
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
*/
