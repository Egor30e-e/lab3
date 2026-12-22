#include "menu.h"
#include <stdio.h>
#include "file.h"
#include "io.h"
#include "sort.h"
#include "stack.h"

void Menu(void) {
    while (true) {
        Stack *s = NewStack();
        if (!s) {
            printf("Ошибка создания стека\n");
            return;
        }

        int ch;
        if (ReadStack(s, stdin)) {
            printf("Стек: ");
            PrintStack(s);

            if (!WriteFile("result.txt", s, "w")) {
                printf("Ошибка записи исходного стека\n");
            } else if (!Sort(s)) {
                printf("Не удалось отсортировать стек\n");
            } else {
                printf("Отсортированный стек: ");
                PrintStack(s);
                if (!WriteFile("result.txt", s, "a")) {
                    printf("Ошибка записи отсортированного стека\n");
                }
            }
        } else if (!feof(stdin)) {
            printf("Не удалось прочитать стек\n");
            while ((ch = getchar()) != '\n' && ch != EOF) {}
        }

        StackFree(s);
        if (feof(stdin) || ferror(stdin)) {
            return;
        }

        printf("Повторить операцию? (y/n): ");
        char answer;
        if (scanf(" %c", &answer) != 1 || (answer != 'y' && answer != 'Y')) {
            return;
        }
        while ((ch = getchar()) != '\n' && ch != EOF) {}
    }
}