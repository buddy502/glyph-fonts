#ifndef ATLAS_H
#define ATLAS_H

#include <stdlib.h>
#include <stdint.h>

// Usefull in instances where the user is able to select a specific
// character index in a string. The speed is almost unnoticeable.
// Temporary struct, updates to cursor later on or deprecated
typedef struct {
    const unsigned char *base;  // string being used
    const unsigned char *ptr;   // starting character
    int pos;
} CodePointCursor;

long get_codepoint(const unsigned char *str, int len, int index, CodePointCursor *cursor);

void get_glyph_format(const unsigned char* font, long codepoint);

#endif
