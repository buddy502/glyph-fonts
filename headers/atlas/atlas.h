#ifndef ATLAS_H
#define ATLAS_H

#include <stdlib.h>
#include <stdint.h>

uint32_t read_u32(const unsigned char *p);
uint16_t read_u16(const unsigned char *p);

// Usefull in instances where the user is able to select a specific
// character index in a string. The speed is almost unnoticeable.
// Temporary struct, updates to cursor later on or deprecated
typedef struct {
    const unsigned char *base;  // string being used
    const unsigned char *ptr;   // starting character
    int pos;
} CodePointCursor;

long getCodePoint(const unsigned char *str, size_t len, int index, CodePointCursor *cursor);

void get_glyph_cmap(const unsigned char* font, long codepoint);

#endif
