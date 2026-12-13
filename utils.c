#include "headers/utils/utils.h"
#include "headers/atlas/atlas.h"

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

unsigned char* read_font_file(const char* font_file, const char* mode) {
    FILE *file = fopen(font_file, mode);

    if (!file) {
        perror("fopen");
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    rewind(file);

    unsigned char* font = malloc(fileSize);

    if (!font) {
        perror("malloc");
        fclose(file);
        return NULL;
    }

    if (fread(font, 1, fileSize, file) != (size_t)fileSize) {
        perror("fread");
        free(font);
        fclose(file);
        return NULL;
    }

    fclose(file);

    return font;
}

// Search through the given font file and go to that table.
const unsigned char* seek_table(const unsigned char* font, const unsigned char* table) {
    uint16_t numTables = read_u16(font + 4);

    for (size_t i = 0; i < numTables; ++i) {
        const unsigned char* entry = font + 12 + (i * 16);
        // We know the table is an array of 4 uint8's, therefore, if we check for the full 4
        // byte array, we could check if they're equal
        if (memcmp(entry, table, 4) == 0) {
            return entry;
        }
    }
    // Handle table not existing
    fprintf(stderr, "ERR in function 'seek_table', Failed to find table in font file, file: %s, line: %d\n", __FILE__, __LINE__);
    return NULL;
}
