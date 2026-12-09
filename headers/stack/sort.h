//
// Created by User on 09.12.2026.
//

#ifndef EGORZAKIROVLAB3_SORT_H
#define EGORZAKIROVLAB3_SORT_H
#include "stack.h"

void Sort(Stack *s);
void Merge(int *data, int *tmp, int left, int mid, int right);
void MergeSortRecursive(int* data, int* tmp, int left, int right);
bool MergeSort(Stack *s);

#endif //EGORZAKIROVLAB3_SORT_H