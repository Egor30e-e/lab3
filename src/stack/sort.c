#include "sort.h"

#include <stdlib.h>

// 5 3 2 1 4
// 3 5 2 1 4
// 3 2 5 1 4
// 2 3 5 1 4
// 1 2 3 5 4
// 1 2 3 4 5

void Sort(Stack *s) {
    for (int i = 1; i < GetSize(s); i++) {
        int num = s -> data[i];
        int j = i; // i - на каком элементе мы сейчас находимся, j - куда мы хотим вставить наш элемент
        while (j > 0 && s -> data[j - 1] > num) { // j > 0 -  то что элементы слева еще существуют
            s -> data[j] = s ->data[j - 1];
            j--;
        }
        // 2 > 0 && 5 > 2
        s -> data[j] = num;
    }
}

// 2 5 8 1 3 7
// 1: 2 5 8
// 2: 1 3 7
// left = 0; mid = 3; right = 6
// 1: 0 1 2
// 2: 3 4 5



void Merge(int *data, int *tmp, int left, int mid, int right) {
    size_t i = left, j = mid, k = left;
    while (i < mid && j < right) {
        if (data[i] <= data[j]) {
            tmp[k] = data[i];
            i++;
        } else {
            tmp[k] = data[j];
            j++;
        }
        k++;
    }

    // data = 2 5 8 1 3 7
    // tmp = 1 2 3 5 7 8
    // i = 2, j = 6, k = 5, mid = 3

    while (i < mid) {
        tmp[k] = data[i];
        i++;
        k++;
    }

    while (j < right) {
        tmp[k] = data[j];
        j++;
        k++;
    }

    for (size_t l = left; l < right; l++) {
        data[l] = tmp[l];
    }
}

// function mergeSortRecursive(a : int[n]; left, right : int):
//     if left + 1 >= right
//         return
//     mid = (left + right) / 2
//     mergeSortRecursive(a, left, mid)
//     mergeSortRecursive(a, mid, right)
//     merge(a, left, mid, right)

void MergeSortRecursive(int* data, int* tmp, int left, int right) {
    if (right - left < 2) {
        return;
    }

    int mid = (left + right) / 2;
    MergeSortRecursive(data, tmp, left, mid);
    MergeSortRecursive(data, tmp, mid, right); // вот это будет выполняться когда выполнится строка 82
    Merge(data, tmp, left, mid, right);
}

// data = 5 3 2 1 4
// tmp - пустой
// left = 0, right = 5
// mid = 2
// То есть левая часть: 5 3
// Правая часть: 2 1 4


bool MergeSort(Stack *s) {
    if (GetSize(s) < 2) {
        return true;
    }

    int *tmp = malloc(GetSize(s) * sizeof(int));
    if (tmp == NULL) {
        return false;
    }

    MergeSortRecursive(s -> data, tmp, 0, GetSize(s));
    free(tmp);
    return true;
}
