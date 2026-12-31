/*
    Create a simple window structure to test the glyphs.
    Window is created using simple Windows functions
*/

#ifndef GLYPH_WINDOW_H
#define GLYPH_WINDOW_H

#include <windows.h> // Main Windows API header

#include "utils.h"

typedef struct {
    unsigned char *font;
    GlyphData *glyphs;
} WindowData;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

int run_window(unsigned char *font, GlyphData *glyphs);

void plot_point(HDC hdc, int x, int y);

#endif // GLYPH_WINDOW_H
