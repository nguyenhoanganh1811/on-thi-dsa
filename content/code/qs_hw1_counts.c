#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define N 10                                   // kích thước mảng ngẫu nhiên của đề
#define MAXCOUNT 20                            // counts luôn < n nên mảng tần số 20 ô là đủ

/* Đổi chỗ hai số nguyên */
void swap(int *x, int *y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}

/* Sinh n số nguyên ngẫu nhiên trong đoạn [min, max] */
void initializeArray(int a[], int n, int min, int max) {
    for (int i = 0; i < n; i++) a[i] = min + rand() % (max - min + 1);
}

/* Partition của Practice 1, có thêm biến đếm số lần được gọi */
int partition(int a[], int left, int right, int *counts) {
    (*counts)++;
    int pivot = right;
    right -= 1;
    while (1) {
        while (a[left] < a[pivot]) left++;
        while (right > left && a[right] > a[pivot]) right--;
        if (left >= right) break;
        swap(&a[left], &a[right]);
        left++;
    }
    swap(&a[left], &a[pivot]);
    return left;
}

/* Quick sort của Practice 2 (không in), truyền counts xuống partition */
void quickSort(int a[], int left, int right, int *counts) {
    if (right - left <= 0) return;
    int p = partition(a, left, right, counts);
    quickSort(a, left, p - 1, counts);
    quickSort(a, p + 1, right, counts);
}

/* 1.2: chạy k lần với mảng ngẫu nhiên n = 10, lập bảng tần số và tính trung bình counts */
void experiment(int k) {
    int freq[MAXCOUNT] = {0};
    long long total = 0;
    int a[SIZE];
    for (int t = 0; t < k; t++) {
        initializeArray(a, N, 0, 99);
        int counts = 0;
        quickSort(a, 0, N - 1, &counts);
        freq[counts]++;
        total += counts;
    }
    printf("k = %d: counts trung binh = %.3f\n", k, (double)total / k);
    printf("  counts | so lan | ti le\n");
    for (int c = 0; c < MAXCOUNT; c++)
        if (freq[c] > 0) printf("  %6d | %6d | %5.1f%%\n", c, freq[c], 100.0 * freq[c] / k);
}

int main() {
    srand((unsigned)time(NULL));

    /* 1.1: đếm counts trên mảng của Practice 2 */
    int a[SIZE] = {3, 1, 2, -4, 5, 10, 6, -4, 11, 9, -2};
    int counts = 0;
    quickSort(a, 0, 10, &counts);
    printf("Mang Practice 2 (n = 11): counts = %d\n\n", counts);

    int ks[4] = {10, 100, 1000, 10000};
    for (int i = 0; i < 4; i++) experiment(ks[i]);
    return 0;
}
