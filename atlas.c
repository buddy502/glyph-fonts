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
        argument1, argument2: the offset (x, y), or the two point numbers to align.
        Transform (optional): a single scale, separate x and y scales, or a 2x2 matrix.
        Instructions (optional): hinting that applies to the whole compound glyph, after the last component.

    In our case, y-axis will be at origin.
*/
