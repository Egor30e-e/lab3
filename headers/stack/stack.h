
#ifndef EGORZAKIROVLAB3_STACK_H
#define EGORZAKIROVLAB3_STACK_H
#include <stdbool.h>

typedef struct Node Node;
struct Node {
    Node *next;
    int elem;
};

typedef struct {
    Node *top;
} Stack;

// Инициализация стека.
Stack* NewStack();

// Добавление нового элемента в конец стека.
bool Push(Stack *s, int elem);

// Проверка на то, что стек не пустой
bool IsEmpty(Stack *s);

// Удаление верхнего элемента Pop.
bool Pop(Stack *s, int *elem);

// Просмотр верхнего элемента Peek
bool Peek(Stack *s, int *elem);

// Очистка стека
void StackFree(Stack *s);

#endif //EGORZAKIROVLAB3_STACK_H