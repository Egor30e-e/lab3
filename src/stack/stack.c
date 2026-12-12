
#include <stdlib.h>
#include <stdio.h>
#include "stack.h"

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
    return s;
}

void Push(Stack *s, int elem) {
    int* new_data = realloc(s -> data, (s -> size + 1) * sizeof(int));
    if (new_data == NULL) {
        printf("Ошибка выделения памяти");
        exit(1);
    }
    s -> data = new_data;
    s -> data[s -> size] = elem;
    s -> size++;
}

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
    free(s);
}