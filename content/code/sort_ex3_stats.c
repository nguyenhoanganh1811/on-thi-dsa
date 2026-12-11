#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAXN 100
#define TRIALS 1000                     // số lần thử cho mỗi kích thước n

/* Sinh n số nguyên ngẫu nhiên trong đoạn [min, max] */
void initializeArray(int arr[], int n, int min, int max) {
    for (int i = 0; i < n; i++) {
        arr[i] = min + rand() % (max - min + 1);
    }
}

/* Chép mảng src sang dst */
void copyArray(int dst[], int src[], int n) {
    for (int i = 0; i < n; i++) dst[i] = src[i];
}

/* Bubble sort có cờ dừng sớm; moves = số lần hoán đổi */
void bubbleSort(int arr[], int n, long long *comps, long long *moves) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            (*comps)++;
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                (*moves)++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

/* Selection sort; moves = số lần hoán đổi */
void selectionSort(int arr[], int n, long long *comps, long long *moves) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            (*comps)++;
            if (arr[j] < arr[minIndex]) minIndex = j;
        }
        if (minIndex != i) {
            int temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
            (*moves)++;
        }
    }
}

/* Insertion sort; moves = số lần dời phần tử */
void insertionSort(int arr[], int n, long long *comps, long long *moves) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0) {
            (*comps)++;
            if (arr[j] <= key) break;
            arr[j + 1] = arr[j];
            (*moves)++;
            j--;
        }
        arr[j + 1] = key;
    }
}

int main() {
    int sizes[] = {10, 20, 50, 100};
    int data[MAXN], arr[MAXN];
    srand((unsigned)time(NULL));

    printf("Trung binh sau %d lan (doi cho = swaps voi bubble/selection, shifts voi insertion)\n", TRIALS);
    printf("  n | thuat toan |   comps | doi cho |   steps\n");
    for (int t = 0; t < 4; t++) {
        int n = sizes[t];
        long long bc = 0, bm = 0, sc = 0, sm = 0, ic = 0, im = 0;
        for (int r = 0; r < TRIALS; r++) {
            initializeArray(data, n, -1000, 1000);
            copyArray(arr, data, n);
            bubbleSort(arr, n, &bc, &bm);
            copyArray(arr, data, n);
            selectionSort(arr, n, &sc, &sm);
            copyArray(arr, data, n);
            insertionSort(arr, n, &ic, &im);
        }
        printf("%3d | bubble     | %7.1f | %7.1f | %7.1f\n", n,
               (double)bc / TRIALS, (double)bm / TRIALS, (double)(bc + bm) / TRIALS);
        printf("    | selection  | %7.1f | %7.1f | %7.1f\n",
               (double)sc / TRIALS, (double)sm / TRIALS, (double)(sc + sm) / TRIALS);
        printf("    | insertion  | %7.1f | %7.1f | %7.1f\n",
               (double)ic / TRIALS, (double)im / TRIALS, (double)(ic + im) / TRIALS);
    }
    return 0;
}
