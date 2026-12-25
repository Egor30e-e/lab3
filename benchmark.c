#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "sort.h"
#include "stack.h"

bool fill_random(Stack *s1, Stack *s2, int n) {
    for (int i = 0; i < n; i++) {
        int num = rand() % 100000;
        if (!Push(s1, num) || !Push(s2, num)) {
            return false;
        }
    }
    return true;
}

int main(void) {
    srand((unsigned int)time(NULL));

    int sizes[] = {100, 250, 500, 1000, 2000, 4000, 8000};;
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);

    const char *csvPath = "results.csv";
    const char *command = "python3 plot.py";
    FILE *script = fopen("build/plot.py", "r");
    if (script) {
        fclose(script);
        csvPath = "build/results.csv";
        command = "cd build && python3 plot.py";
    }

    FILE *csv = fopen(csvPath, "w");
    if (csv == NULL) {
        perror("Не удалось создать CSV-файл");
        return 1;
    }

    if (fprintf(csv, "Size,Method_Include_Time,Method_Merge_Time\n") < 0) {
        fclose(csv);
        return 1;
    }

    for (int i = 0; i < num_sizes; i++) {
        int n = sizes[i];
        Stack *s1 = NewStack();
        Stack *s2 = NewStack();

        if (!s1 || !s2 || !fill_random(s1, s2, n)) {
            StackFree(s1);
            StackFree(s2);
            fclose(csv);
            return 1;
        }

        clock_t start = clock();
        bool inserted = Sort(s1);
        double insertion = (double)(clock() - start) / CLOCKS_PER_SEC;

        start = clock();
        bool merged = MergeSort(s2);
        double merge = (double)(clock() - start) / CLOCKS_PER_SEC;

        int a, b, previous = 0;
        int j = 0;
        while (j < n && Pop(s1, &a) && Pop(s2, &b)) {
            if (a != b || (j > 0 && a < previous)) {
                break;
            }
            previous = a;
            j++;
        }
        if (!inserted || !merged || j != n || Pop(s1, NULL) || Pop(s2, NULL)) {
            StackFree(s1);
            StackFree(s2);
            fclose(csv);
            fprintf(stderr, "Ошибка сортировки при N = %d\n", n);
            return 1;
        }

        StackFree(s1);
        StackFree(s2);

        if (fprintf(csv, "%d,%.6f,%.6f\n", n, insertion, merge) < 0) {
            fclose(csv);
            return 1;
        }
        printf("N = %d | Вставки: %.6f с | Слияние: %.6f с\n", n, insertion, merge);
    }

    if (fclose(csv) != 0) {
        perror("Ошибка сохранения CSV");
        return 1;
    }

    printf("Запуск Python для построения графиков...\n");
    if (system(command) != 0) {
        fprintf(stderr, "Ошибка при выполнении Python-скрипта\n");
        return 1;
    }

    return 0;
}