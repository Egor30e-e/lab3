
#include <stdlib.h>
#include <stdio.h>
#include "stack.h"


Stack* NewStack() {
    Stack *s= malloc(sizeof(Stack));
    if (s != NULL) {
        s -> top = NULL;
    }
    return s;
}


bool Push(Stack *s, int item) {
    Node* node = malloc(sizeof(Node));
    if (node == NULL) {
        return false;
    }

    node -> elem = item;
    node -> next = s -> top;
    s -> top = node;
    return true;
}

//  1 2 3 4 5
bool IsEmpty(Stack *s) {
    return s -> top == NULL;
}

bool Pop(Stack *s, int *elem) {
    if (!Peek(s, elem)) {
        return false;
    }
    Node *del = s -> top;
    s -> top = del -> next;
    free(del);
    return true;
}

bool Peek(Stack *s, int *elem) {
    if (IsEmpty(s)) {
        return false;
    }
    *elem = s -> top -> elem;
    return true;
}

void StackFree(Stack *s) {
    if (s == NULL) {
        return;
    }
    int elem;
    while (Pop(s, &elem)) {} // заглушка
    free(s);
}

