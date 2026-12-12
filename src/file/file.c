//
// Created by Ilya Atmazhitov on 11.12.2026.
//

#include "file.h"

#include <stdio.h>

bool WriteFile(char *fileName, Stack *s, char *mode) {
    FILE *f = fopen(fileName, mode); // открываем файл с действием, которое мы передали

    if (!f) {
        return false;
    }

    for (size_t i = 0; i < GetSize(s); i++) {
        fprintf(f, "%d ", s -> data[i]);
    }
    fprintf(f, "\n");
    fclose(f);
    return true;
}
// mode - "r", "w", "a" - добавление в конец файла, r+, w+, a+

bool ReadFile(char *fileName) {
    FILE *f = fopen(fileName, "r");

    if (!f) {
        return false;
    }

    int ch;
    while ((ch = fgetc(f)) != EOF) {
        putchar(ch);
    }

    fclose(f);
    return true;
}

