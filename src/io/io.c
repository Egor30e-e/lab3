//
// Created by Ilya Atmazhitov on 11.12.2026.
//


#include "io.h"

#include <stdlib.h>

bool ReadStack(Stack *s,  FILE *stream) {
    int num;
    int ch;

    printf("Введите стек: ");
    while (fscanf(stream, "%d", &num) == 1) {
        Push(s, num);
        // Считываем следующий символ после числа
        ch = fgetc(stream);
        while (ch == ' ') { // пропускаем пробелы
            ch = fgetc(stream);
        }
        if (ch == '\n' || ch == EOF) {
            return true;
        }

        ungetc(ch, stream); // возвращаем считанный символ в поток
    }
    return false;
}
// 5 2 4 5 6

void PrintStack(Stack *s) {
    for (size_t i = 0; i < GetSize(s); i++) {
        printf("%d ", s->data[i]);
    }

    printf("\n");
}

