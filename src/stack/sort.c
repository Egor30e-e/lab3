#include "sort.h"

bool Insert(Stack *s, Stack *sorted, int item) {
    int value;
    while (Pop(sorted, &value)) {
        if (value <= item) {
            return Push(sorted, value) && Push(sorted, item);
        }
        if (!Push(s, value)) return false;
    }
    return Push(sorted, item);
}

bool Sort(Stack *s) {
    if (!s) return false;
    Stack *sorted = NewStack();
    if (!sorted) return false;

    int item;
    while (Pop(s, &item)) {
        if (!Insert(s, sorted, item)) {
            StackFree(sorted);
            return false;
        }
    }
    while (Pop(sorted, &item)) {
        if (!Push(s, item)) {
            StackFree(sorted);
            return false;
        }
    }
    StackFree(sorted);
    return true;
}

bool Merge(Stack *s, Stack *left, Stack *right, bool ascending) {
    int a, b;
    bool hasA = Pop(left, &a);
    bool hasB = Pop(right, &b);

    while (hasA && hasB) {
        if (ascending ? a >= b : a <= b) {
            if (!Push(s, a)) return false;
            hasA = Pop(left, &a);
        } else {
            if (!Push(s, b)) return false;
            hasB = Pop(right, &b);
        }
    }
    while (hasA) {
        if (!Push(s, a)) return false;
        hasA = Pop(left, &a);
    }
    while (hasB) {
        if (!Push(s, b)) return false;
        hasB = Pop(right, &b);
    }
    return true;
}

bool Split(Stack *s, Stack *left, Stack *right) {
    int item;
    while (Pop(s, &item)) {
        if (!Push(left, item)) return false;
        if (Pop(s, &item) && !Push(right, item)) return false;
    }
    return true;
}

bool MergeSortRecursive(Stack *s, bool ascending) {
    int a, b;
    if (!Pop(s, &a)) return true;
    if (!Pop(s, &b)) return Push(s, a);

    Stack *left = NewStack();
    Stack *right = NewStack();
    if (!left || !right) {
        StackFree(left);
        StackFree(right);
        return false;
    }

    bool result = Push(left, a) && Push(right, b);
    if (result) result = Split(s, left, right);
    if (result) result = MergeSortRecursive(left, !ascending);
    if (result) result = MergeSortRecursive(right, !ascending);
    if (result) result = Merge(s, left, right, ascending);

    StackFree(left);
    StackFree(right);
    return result;
}

bool MergeSort(Stack *s) {
    return s && MergeSortRecursive(s, true);
}
