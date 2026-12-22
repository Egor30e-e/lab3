#include "file.h"
#include "io.h"
#include <stdio.h>

bool WriteFile(char *fileName, Stack *s, char *mode) {
    FILE *f = fopen(fileName, mode); // открываем файл с действием, которое мы передали

    if (!f) {
        return false;
    }
    if (!WriteStack(s, f)) {
        fclose(f);
        return false;
    }
    return fclose(f) == 0;
}

bool ReadFile(char *fileName) {
    FILE *f = fopen(fileName, "r");

    if (!f) {
        return false;
    }

    int ch;
    while ((ch = fgetc(f)) != EOF) {
        printf("%c", ch);
    }

    return fclose(f) == 0;
}

