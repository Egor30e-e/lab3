
#ifndef EGORZAKIROVLAB3_STACK_H
#define EGORZAKIROVLAB3_STACK_H
#include <stdbool.h>


 typedef struct Node {
    struct Node *next;
    int elem;
}Node;

typedef struct {
    Node *top;
} Stack;

// Инициализация стека.
Stack* NewStack();//

// Добавление нового элемента в конец стека.
bool Push(Stack *s, int elem);

// Удаление верхнего элемента Pop.
bool Pop(Stack *s, int *item);

// Очистка стека
void StackFree(Stack *s);//

#endif //EGORZAKIROVLAB3_STACK_H