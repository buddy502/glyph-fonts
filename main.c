#include <wchar.h>
#include <locale.h>

#include <stdio.h>
#include <string.h>

#include "headers/atlas/atlas.h"

int main(void) {
    setlocale(LC_ALL, "");

    FILE *file = fopen("fonts/Segoe_UI.ttf", "rb");

    if (!file) {
        perror("fopen");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    rewind(file);

    unsigned char *font = malloc(fileSize);

    if (!font) {
        perror("malloc");
        fclose(file);
        return 1;
    }

    if (fread(font, 1, fileSize, file) != (size_t)fileSize) {
        perror("fread");
        free(font);
        fclose(file);
        return 1;
    }

    fclose(file);

    find_cmap(font);

    free(font);

    unsigned char hexval[] = {0xD0, 0x90};
    int len = strlen((const char*)hexval);
    CodePointCursor cur = {0};

    long codepoint = getCodePoint(hexval, len, 0, &cur);

    printf("U+%04lX\n", codepoint);


    return 0;
}
