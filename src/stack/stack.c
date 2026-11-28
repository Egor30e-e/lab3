//
// Created by User on 28.11.2026.
//
#include <stdlib.h>
#include <stdio.h>
#include "../../headers/stack/stack.h"

Stack* NewStack(size_t start_capacity) {
    Stack *s = malloc(sizeof(Stack));

    if (s == NULL) {
        printf("Ошибка выделения памяти");
        exit(1);
    }

    if (start_capacity == 0) {
        start_capacity = 1;
    }

    s -> data = malloc(sizeof(int) * start_capacity);
    if (s -> data == NULL) {
        printf("Ошибка выделения памяти");
        exit(1);
    }
    s -> size = 0;
    s -> capacity = start_capacity;
    return s;
}

void Push(Stack *s, int elem) {
    if (s -> size == s -> capacity) {
        s -> capacity *= 2;
        int* new_data = realloc(s -> data, s -> capacity * sizeof(int));
        if (new_data == NULL) {
            printf("Ошибка выделения памяти");
            exit(1);
        }
        s -> data = new_data;
    }
    s -> data[s -> size] = elem;
    s -> size++;
}

// [1, 2, 3, 4]
// Мы хотим добавить 5, но места нет
// => мы перевыделяем память => new_data = [1, 2, 3, 4, _, _, _, _]
// Теперь нам нужно записать в конец 5, НО мы уже должны использовать перевыделенный массив.
// Поэтому, мы меняем указатель, так как старый массив нам уже не нужен (он маленький, нам для нового элемента нужен new_data)

bool IsEmpty(Stack *s) {
    return s -> size == 0;
}

int Pop(Stack *s) {
    if (IsEmpty(s)) {
        printf("Стек пуст");
        exit(1);
    }

    return s -> data[--s->size];
}

int Peek(Stack *s) {
    if (IsEmpty(s)) {
        printf("Стек пуст");
        exit(1);
    }

    return s -> data[s->size - 1];
}

size_t GetSize(Stack *s) {
    return s -> size;
}

void StackFree(Stack *s) {
    free(s -> data);
    s -> data = NULL;
    s -> size = s -> capacity = 0;
    free(s);
}
