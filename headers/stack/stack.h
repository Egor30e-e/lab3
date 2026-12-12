//
// Created by Ilya Atmazhitov on 28.11.2026.
//

#ifndef EGORZAKIROVLAB3_STACK_H
#define EGORZAKIROVLAB3_STACK_H
#include <stdbool.h>
#include <stddef.h>

typedef struct {
    int *data;
    size_t size;
} Stack;

// Инициализация стека.
Stack* NewStack(size_t start_capacity);

// Добавление нового элемента в конец стека.
void Push(Stack *s, int elem);

// Проверка на то, что стек не пустой
bool IsEmpty(Stack *s);

// Удаление верхнего элемента Pop.
int Pop(Stack *s);

// Просмотр верхнего элемента Peek
int Peek(Stack *s);

// Получение размера стека
size_t GetSize(Stack *s);

// Очистка стека
void StackFree(Stack *s);

#endif //EGORZAKIROVLAB3_STACK_H