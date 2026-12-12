
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "sort.h"
#include "stack.h"

void fill_random(Stack *s1, Stack *s2, int n) {
    for (int i = 0; i < n; i++) {
        int num = rand() % 100000;
        Push(s1, num);
        Push(s2, num);
    }
}


int main(void) {
    srand((unsigned int)time(NULL));

    int sizes[] = {5000, 10000, 20000, 30000, 40000, 50000, 75000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);

    FILE *csv = fopen("results.csv", "w");
    if (csv == NULL) {
        perror("Не удалось создать CSV-файл");
        return 1;
    }

    fprintf(csv, "Size,Method_Include_Time,Method_Merge_Time\n");

    for (int i = 0; i < num_sizes; i++) {
        int n = sizes[i];
        Stack *s1 = NewStack(n);
        Stack *s2 = NewStack(n);

        fill_random(s1, s2, n);

        clock_t start_include = clock();
        Sort(s1);
        double time_include = (double)(clock() - start_include) / CLOCKS_PER_SEC;

        clock_t start_merge = clock();
        MergeSort(s2);
        double time_merge = (double)(clock() - start_merge) / CLOCKS_PER_SEC;

        fprintf(csv, "%d,%.6f,%.6f\n", n, time_include, time_merge);
        printf("N = %d | Метод включения: %.6f с | Метод слияния: %.6f с\n", n, time_include, time_merge);

        StackFree(s1);
        StackFree(s2);
    }

    fclose(csv);

    printf("Запуск Python для построения графиков...\n");
    int status = system("python3 plot.py");
    if (status != 0) {
        fprintf(stderr, "Ошибка при выполнении Python-скрипта\n");
        return 1;
    }

    return 0;
}

