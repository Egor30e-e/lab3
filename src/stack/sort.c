#include "sort.h"
#include <stdlib.h>

void Sort(Stack *s) {
    Node *res = NULL; // первый отсортированный элемент списка
    Node *curr = s -> top;
    while (curr != NULL) {
        Node *next = curr -> next;
        if (res == NULL || curr -> elem < res -> elem) {
            curr -> next = res;
            res = curr;
        } else {
            Node *find = res;
            while (find -> next != NULL && find -> next -> elem <= curr -> elem) {
                find = find -> next;
            }
            curr -> next = find -> next;
            find -> next = curr;
        }
        curr = next;
    }
    s -> top = res;
}

Node* Merge(Node *a, Node *b) {
    Node item;
    item.next = NULL;
    item.elem = 0;
    Node *tail = &item;
    while (a != NULL && b != NULL) {
        if (a -> elem <= b -> elem) {
            tail -> next = a;
            a = a -> next;
        } else {
            tail -> next = b;
            b = b -> next;
        }
        tail = tail -> next;
    }
    tail -> next = a != NULL ? a : b;
    return item.next;
}

Node* MergeSortRecursive(Node *top) {
    if (top == NULL || top -> next == NULL) {
       return top;
    }

    Node *slow = top;
    Node *fast = top -> next;
    while (fast != NULL && fast -> next != NULL) {
        slow = slow -> next;
        fast = fast -> next -> next;
    }

    Node* right = slow -> next;
    slow -> next = NULL;

    Node *left = MergeSortRecursive(top);
    right = MergeSortRecursive(right);
    return Merge(left, right);
}

void MergeSort(Stack *s) {
    s -> top = MergeSortRecursive(s->top);
}

