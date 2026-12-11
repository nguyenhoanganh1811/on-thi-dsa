#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

/* Sinh n số nguyên ngẫu nhiên trong đoạn [min, max] */
void initializeArray(int arr[], int n, int min, int max) {
    for (int i = 0; i < n; i++) {
        arr[i] = min + rand() % (max - min + 1);
    }
}

/* Đổi chỗ hai giá trị qua con trỏ */
void swap(int *x, int *y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}

/* bubbleSort của slide, thêm *comps đếm số lần so sánh arr[j-1] > arr[j] */
void bubbleSort(int arr[], int n, int *swaps, int *comps) {
    *swaps = 0;
    *comps = 0;
    for (int i = 0; i < n; i++) {
        for (int j = n - 1; j > i; j--) {
            (*comps)++;
            if (arr[j - 1] > arr[j]) {
                swap(arr + j - 1, arr + j);
                (*swaps)++;
            }
        }
    }
}

/* Trung bình comps (và swaps) qua `runs` mảng ngẫu nhiên kích thước n */
void experiment(int n, int runs) {
    int arr[SIZE], swaps, comps;
    long long totalC = 0, totalS = 0;
    for (int t = 0; t < runs; t++) {
        initializeArray(arr, n, -1000, 1000);
        bubbleSort(arr, n, &swaps, &comps);
        totalC += comps;
        totalS += swaps;
    }
    printf("n = %3d, %5d lan: comps TB = %8.2f, swaps TB = %8.2f\n",
           n, runs, (double)totalC / runs, (double)totalS / runs);
}

int main() {
    int arr[SIZE], swaps, comps;
    srand((unsigned)time(NULL));

    /* Yêu cầu 1: sắp xếp mảng 20 phần tử ngẫu nhiên */
    initializeArray(arr, 20, -100, 100);
    bubbleSort(arr, 20, &swaps, &comps);
    for (int i = 0; i < 20; i++) printf("%d ", arr[i]);
    printf("\n");

    /* Yêu cầu 2: n = 20, số lần sinh mảng thay đổi */
    int runs[] = {10, 20, 50, 100, 1000, 10000};
    for (int r = 0; r < 6; r++) experiment(20, runs[r]);

    /* Yêu cầu 3: kích thước mảng thay đổi */
    for (int n = 10; n <= 100; n += 10) experiment(n, 1000);
    return 0;
}
