
#include "menu.h"

#include <stdio.h>

#include "file.h"
#include "io.h"
#include "sort.h"
#include "stack.h"

void Menu() {
    while (true) {
        Stack *s = NewStack(5);

        if (!s) {
            printf("Ошибка создания стека!");
            return;
        }

        if (ReadStack(s, stdin)) {
            printf("Стек: ");
            PrintStack(s);

            if (WriteFile("result.txt", s, "w")) {
                Sort(s);

                printf("Отсортированный стек: ");
                PrintStack(s);
                if (!WriteFile("result.txt", s, "a")) {
                    printf("Ошибка записи файла\n");
                }
            } else {
                printf("Ошибка записи файла\n");
            }
        } else {
            printf("Не смогли прочитать стек");
        }
        StackFree(s);
        char answer;
        printf("Повторим ли операцию?(y/n): ");
        scanf("%c", &answer);
        if (answer == 'y') {
            continue;
        } else {
            break;
        }
    }
}
