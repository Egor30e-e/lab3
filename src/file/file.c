#include "file.h"

#include <stdio.h>

bool WriteFile(char *fileName, Stack *s, char *mode) {
    FILE *f = fopen(fileName, mode); // открываем файл с действием, которое мы передали

    if (!f) {
        return false;
    }

    Node *curr = s -> top;
    while (curr != NULL) {
        fprintf(f, "%d ", curr -> elem);
        curr = curr -> next;
    }
    fprintf(f, "\n");
    fclose(f);
    return true;
}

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

