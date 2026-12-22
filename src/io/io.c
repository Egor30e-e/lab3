#include "io.h"

#include <stdio.h>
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

void PrintStack(Stack *s) {
  WriteStack(s,stdout);
}
bool WriteStack(Stack *s, FILE *stream) {
    if (!s || !stream) {
        return false;
    }

    Stack *tmp = NewStack();
    if (!tmp) {
        return false;
    }

    int item;
    while (Pop(s, &item)) {
        if (!Push(tmp, item)) {
            Push(s, item);
            break;
        }
        fprintf(stream, "%d ", item);
    }

    while (Pop(tmp, &item)) {
        if (!Push(s, item)) {
            break;
        }
    }

    StackFree(tmp);
    return fprintf(stream, "\n") >= 0;
}
