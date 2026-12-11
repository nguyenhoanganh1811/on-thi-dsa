#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10

/* Sinh n số nguyên ngẫu nhiên trong đoạn [min, max] */
void initializeArray(int arr[], int n, int min, int max) {
    for (int i = 0; i < n; i++) {
        arr[i] = min + rand() % (max - min + 1);
    }
}

/* In mảng trên một dòng */
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

/* Selection sort có đếm:
   comps: số lần so sánh hai phần tử trong mảng
   swaps: số lần hoán đổi vị trí hai phần tử */
void selectionSort(int arr[], int n, int *comps, int *swaps) {
    *comps = 0;
    *swaps = 0;
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            (*comps)++;                         // mỗi lần so sánh arr[j] với arr[minIndex]
            if (arr[j] < arr[minIndex]) minIndex = j;
        }
        if (minIndex != i) {
            int temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
            (*swaps)++;                         // chỉ đếm khi thật sự hoán đổi
        }
    }
}

/* Câu 2: chạy k lần, tính comps, swaps, steps trung bình
   và lập bảng tần số cho swaps (swaps chỉ có thể từ 0 đến N - 1) */
void experiment(int k) {
    int arr[N], comps, swaps;
    long long totalC = 0, totalS = 0;
    int freq[N] = {0};                          // freq[s] = số lần swaps == s

    for (int t = 0; t < k; t++) {
        initializeArray(arr, N, -1000, 1000);
        selectionSort(arr, N, &comps, &swaps);
        totalC += comps;
        totalS += swaps;
        freq[swaps]++;
    }
    printf("=== k = %d ===\n", k);
    printf("comps TB = %.2f, swaps TB = %.2f, steps TB = %.2f\n",
           (double)totalC / k, (double)totalS / k, (double)(totalC + totalS) / k);
    printf("swaps    :");
    for (int s = 0; s < N; s++) printf(" %6d", s);
    printf("\ntan so   :");
    for (int s = 0; s < N; s++) printf(" %6d", freq[s]);
    printf("\n\n");
}

int main() {
    int arr[N], comps, swaps;
    srand((unsigned)time(NULL));

    /* Câu 1: kiểm tra với một mảng ngẫu nhiên n = 10 */
    initializeArray(arr, N, -100, 100);
    printf("Truoc: ");
    printArray(arr, N);
    selectionSort(arr, N, &comps, &swaps);
    printf("Sau:   ");
    printArray(arr, N);
    printf("comps = %d, swaps = %d\n\n", comps, swaps);

    /* Câu 2 */
    experiment(100);
    experiment(1000);
    experiment(10000);
    experiment(100000);
    return 0;
}
