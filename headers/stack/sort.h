//
// Created by User on 09.12.2026.
//

#ifndef EGORZAKIROVLAB3_SORT_H
#define EGORZAKIROVLAB3_SORT_H
#include "stack.h"

void Sort(Stack *s);
Node* Merge(Node *a, Node *b) ;
Node* MergeSortRecursive(Node *top);
void MergeSort(Stack *s);

#endif //EGORZAKIROVLAB3_SORT_H