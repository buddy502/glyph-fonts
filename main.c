#include <wchar.h>
#include <locale.h>

#include <stdio.h>
#include <string.h>

#include "headers/atlas/atlas.h"

int main(void) {
    setlocale(LC_ALL, "");

    wchar_t font[] = L"fonts/Segoe_UI.ttf";

    unsigned char hexval[] = {0xD0, 0x96, 0};
    int len = strlen((const char*)hexval);
    CodePointCursor cur = {0};

    long codepoint = getCodePoint(hexval, len, 0, &cur);

    printf("%lx\n", codepoint);

    return 0;
}
