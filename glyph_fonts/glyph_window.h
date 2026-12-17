/*
    Create a simple window structure to test the glyphs.
    Window is created using simple Windows functions
*/

#ifndef GLYPH_WINDOW_H
#define GLYPH_WINDOW_H

#include <windows.h> // Main Windows API header

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow);

#endif // GLYPH_WINDOW_H
