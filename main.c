#include "headers/atlas/atlas.h"
#include "headers/utils/utils.h"

#include <locale.h>

#include <stdio.h>
#include <string.h>


int main(void) {
    setlocale(LC_ALL, "");

    char *font_file = "fonts/Segoe_UI.ttf";
    char *mode = "rb";

    unsigned char* font = read_font_file(font_file, mode); 

    //find_cmap(font);
    find_head(font);

    get_glyph_cmap(font);

    free(font);

    //unsigned char hexval[] = {0xD0, 0x90};
    //int len = strlen((const char*)hexval);
    //CodePointCursor cur = {0};
    //long codepoint = getCodePoint(hexval, len, 0, &cur);
    //printf("U+%04lX\n", codepoint);

    return 0;
}
