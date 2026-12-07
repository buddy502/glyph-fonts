#ifndef ATLAS_H
#define ATLAS_H

#include <stdlib.h>

// Usefull in instances where the user is able to select a specific
// character index in a string. The speed is almost unnoticeable.
typedef struct {
    const unsigned char *base;  // string being used
    const unsigned char *ptr;   // starting character
    int pos;
} CodePointCursor;

long getCodePoint(const unsigned char *str, size_t len, int index, CodePointCursor *cursor);

void find_cmap(const unsigned char *font);

#endif
