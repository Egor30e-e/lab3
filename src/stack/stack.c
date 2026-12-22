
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

bool Pop(Stack *s,int *item) {
    if (s->top == NULL) {
        return false;
    }
    Node *del = s -> top;
    if (item) {
        *item = del -> elem;
    }
    s -> top = del -> next;
    free(del);
    return true;
}

void StackFree(Stack *s) {
    if (s == NULL) {
        return;
    }
    while (Pop(s,NULL)) {}
    free(s);
}

