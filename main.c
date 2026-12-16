#include "glyph_fonts/atlas.h"
#include "glyph_fonts/utils.h"

#include <locale.h>

#include <stdio.h>
#include <string.h>


int main(void) {
    setlocale(LC_ALL, "");

    char *font_file = "fonts/DejaVuSansMono-format0.ttf";
    char *mode = "rb";

    /*
        Test code, in a real application you would probably draw the text to a 
        window instead.
    */
    uint32_t hexval[] = {0x2593};
    int len = strlen((const char*)hexval);
    CodePointCursor cur = {0};
    long codepoint = getCodePoint((const unsigned char*)hexval, 0, &cur);

    unsigned char* str_codepoint = str_from_codepoint(codepoint);
    printf("%p\n", str_codepoint);

    unsigned char* font = read_font_file(font_file, mode); 

    find_cmap(font);
    find_head(font);

    get_glyph_format(font, codepoint);

    free(font);

    return 0;
}
