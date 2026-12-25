#include "glyph_fonts/atlas.h"
#include "glyph_fonts/utils.h"
#include "glyph_fonts/glyph_window.h"

#include <locale.h>

#include <stdio.h>
#include <string.h>

int main(void) {
    setlocale(LC_ALL, "");

    char *font_file = "fonts/DejaVuSansMono-format0.ttf";
    char *mode = "rb";

    unsigned char test_str[] = "Hello, World!";


    unsigned char hexval[] = {0xC3, 0xA9};
    int len = strlen((const char*)hexval);
    CodePointCursor cur = {0};
    long codepoint = get_codepoint(hexval, len, 0, &cur);

    unsigned char* str_codepoint = hex_from_codepoint(codepoint);

    unsigned char* font = read_font_file(font_file, mode); 

    //find_cmap(font);
    //find_head(font);

    //read_simple_glyph(font, test_str);

    //get_glyph_format(font, codepoint);

    GlyphData glyphdata = {0};
    show_glyph_textures(font, &glyphdata);
    free_glyph_data(&glyphdata);

    free(font);

    // so much fricken red squiggly lines :(
    return WinMain(GetModuleHandle(NULL), NULL, GetCommandLineA(), SW_SHOWDEFAULT);
}
