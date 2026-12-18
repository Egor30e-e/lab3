#include <string.h>
#include <stdio.h>
#include "headers/file/file.h"
#include "headers/menu/menu.h"

int main(int argc, char *argv[]) {
    if (argc == 1) {
        Menu();
        return 0;
    }

    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        if (ReadFile(argv[2])) {
            return 0;
        }
        printf("Ошибка чтения файла\n");
        return 1;
    }
    printf("Неправильно записаны аргументы");
    return 1;

}

