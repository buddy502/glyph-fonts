#include "headers/atlas/atlas.h"
#include "headers/utils/utils.h"

#include <locale.h>

#include <stdio.h>
#include <string.h>


int main(void) {
    setlocale(LC_ALL, "");

    char *font_file = "fonts/DejaVuSansMono-format0.ttf";
    char *mode = "rb";

    unsigned char hexval[] = {0x41};
    int len = strlen((const char*)hexval);
    CodePointCursor cur = {0};
    long codepoint = getCodePoint(hexval, len, 0, &cur);

    unsigned char* font = read_font_file(font_file, mode); 

    //find_cmap(font);
    find_head(font);

    get_glyph_cmap(font, codepoint);

    free(font);


    return 0;
}
