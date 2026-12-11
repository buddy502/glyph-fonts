#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>

unsigned char* read_font_file(const char* font_file, const char* mode);

const unsigned char* seek_table(const unsigned char* font, const unsigned char* table);

#endif
