#include <stdio.h>
#include <stdbool.h>

#define N 10

/* In mảng trên một dòng */
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

/* Chép mảng src sang dst để ba thuật toán chạy trên cùng dữ liệu */
void copyArray(int dst[], int src[], int n) {
    for (int i = 0; i < n; i++) dst[i] = src[i];
}

/* Bubble sort có cờ dừng sớm. moves = số lần hoán đổi */
void bubbleSort(int arr[], int n, int *comps, int *moves) {
    *comps = 0;
    *moves = 0;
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

/* Selection sort. moves = số lần hoán đổi */
void selectionSort(int arr[], int n, int *comps, int *moves) {
    *comps = 0;
    *moves = 0;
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

/* Insertion sort. moves = số lần dời phần tử (shifts) */
void insertionSort(int arr[], int n, int *comps, int *moves) {
    *comps = 0;
    *moves = 0;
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
    int data[N] = {3, 1, 8, 2, 6, 5, 3, 9, 1, 0};
    int arr[N], comps, moves;

    printf("Mang: ");
    printArray(data, N);

    copyArray(arr, data, N);
    bubbleSort(arr, N, &comps, &moves);
    printf("bubbleSort   : comps = %2d, swaps  = %2d, steps = %2d\n", comps, moves, comps + moves);

    copyArray(arr, data, N);
    selectionSort(arr, N, &comps, &moves);
    printf("selectionSort: comps = %2d, swaps  = %2d, steps = %2d\n", comps, moves, comps + moves);

    copyArray(arr, data, N);
    insertionSort(arr, N, &comps, &moves);
    printf("insertionSort: comps = %2d, shifts = %2d, steps = %2d\n", comps, moves, comps + moves);

    printf("Ket qua: ");
    printArray(arr, N);
    return 0;
}
