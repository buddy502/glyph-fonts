#include "glyph_fonts/glyph_window.h"
#include "glyph_fonts/utils.h"

static void on_paint(HWND hwnd, WindowData *data) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);

    if (data) show_glyph_textures(hdc, data->font, data->glyphs);

    EndPaint(hwnd, &ps);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    // Save the data passed to CreateWindowEx so WindowProc can use it
    if (uMsg == WM_NCCREATE) {
        CREATESTRUCT *cs = (CREATESTRUCT *)lParam;
        SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)cs->lpCreateParams);
    }
    WindowData *data = (WindowData *)GetWindowLongPtr(hwnd, GWLP_USERDATA);

    switch (uMsg) {
        case WM_DESTROY:
            PostQuitMessage(0);     // ends the message loop in run_window
            return 0;
        case WM_PAINT:
            on_paint(hwnd, data);
            return 0;
        default:
            break;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

// Opens the window and returns when it is closed. Can be called more than once.
int run_window(unsigned char *font, GlyphData *glyphs) {
    const char CLASS_NAME[] = "WindowClass";
    HINSTANCE hInstance = GetModuleHandle(NULL);

    static ATOM atom;               // the class can only be registered once
    if (!atom) {
        WNDCLASS wc = {0};
        wc.lpfnWndProc   = WindowProc;
        wc.hInstance     = hInstance;
        wc.lpszClassName = CLASS_NAME;
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
        wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
        atom = RegisterClass(&wc);
    }
    if (!atom) {
        MessageBox(NULL, "Window Registration Failed!", "Error", MB_ICONERROR);
        return 1;
    }

    WindowData data = { font, glyphs };     // stays valid until this function returns

    // Create the window
    HWND hwnd = CreateWindowEx(
            0, CLASS_NAME, "Test Glyphs Window",
            WS_OVERLAPPEDWINDOW,
            CW_USEDEFAULT, CW_USEDEFAULT, 800, 600,
            NULL, NULL, hInstance, &data
            );

    if (!hwnd) {
        MessageBox(NULL, "Window Creation Failed!", "Error", MB_ICONERROR);
        return 1;
    }

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);

    // Message loop
    MSG msg = {0};
    while (GetMessage(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int) msg.wParam;
}

// Plot (x, y) in window
void plot_point(HDC hdc, int x, int y) {
    // Stock DC pen/brush: nothing to create or delete, so nothing can leak
    HGDIOBJ oldPen   = SelectObject(hdc, GetStockObject(DC_PEN));
    HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(DC_BRUSH));
    SetDCPenColor(hdc, RGB(255, 0, 0));
    SetDCBrushColor(hdc, RGB(255, 0, 0));

    // draw line between each point type shiii

    // Right and bottom edges are excluded, hence the +1
    Ellipse(hdc, x - 3, y - 3, x + 3 + 1, y + 3 + 1);

    // Restore so the caller's HDC is left unchanged
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
}
