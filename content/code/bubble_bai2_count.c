#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define N 10

/* Sinh n số nguyên ngẫu nhiên trong đoạn [min, max] */
void initializeArray(int array[], int n, int min, int max) {
    for (int i = 0; i < n; i++) {
        array[i] = min + rand() % (max - min + 1);
    }
}

/* Bubble sort có đếm:
   comps: số lần so sánh hai phần tử trong mảng
   swaps: số lần hoán đổi vị trí hai phần tử */
void bubbleSort(int array[], int n, int *comps, int *swaps) {
    *comps = 0;
    *swaps = 0;
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            (*comps)++;
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
                (*swaps)++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

/* Thực nghiệm k lần với mảng ngẫu nhiên n = 10.
   In 5 observation đầu (như mẫu bảng của slide) và trung bình. */
void experiment(int k) {
    int array[N], comps, swaps;
    long long totalC = 0, totalS = 0;

    printf("=== k = %d ===\n", k);
    printf("Observation |");
    for (int t = 1; t <= 5; t++) printf(" %4d", t);
    printf(" | Trung binh\n");

    int c5[5], s5[5];
    for (int t = 0; t < k; t++) {
        initializeArray(array, N, -1000, 1000);
        bubbleSort(array, N, &comps, &swaps);
        if (t < 5) { c5[t] = comps; s5[t] = swaps; }
        totalC += comps;
        totalS += swaps;
    }
    printf("comps       |");
    for (int t = 0; t < 5; t++) printf(" %4d", c5[t]);
    printf(" | %.2f\n", (double)totalC / k);
    printf("swaps       |");
    for (int t = 0; t < 5; t++) printf(" %4d", s5[t]);
    printf(" | %.2f\n\n", (double)totalS / k);
}

int main() {
    srand((unsigned)time(NULL));
    experiment(100);
    experiment(1000);
    experiment(10000);
    return 0;
}
