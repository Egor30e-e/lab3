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

void PrintStack(Stack *s) {
    Node *curr = s -> top;

    while (curr != NULL) {
        printf("%d ", curr -> elem);
        curr = curr -> next;
    }
    printf("\n");
}

