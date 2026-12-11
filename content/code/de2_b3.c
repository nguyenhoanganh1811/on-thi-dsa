#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define SIZE 100

int partitions = 0;     // số lần gọi partition
int calls = 0;          // số lời gọi binarySearch đệ quy

/* Đổi chỗ hai số nguyên */
void swap(int *x, int *y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}

/* In mảng a[0..n-1] */
void printArray(int a[], int n) {
    for (int i = 0; i < n; i++) printf(i ? " %d" : "%d", a[i]);
    printf("\n");
}

/* Partition 5 bước của slide DSA08, pivot = phần tử cuối đoạn */
int partition(int a[], int left, int right) {
    int pivot = right;
    right -= 1;
    while (1) {
        while (a[left] < a[pivot]) left++;                    // bước 2
        while (right > left && a[right] > a[pivot]) right--;  // bước 3
        if (left >= right) break;                             // bước 4
        swap(&a[left], &a[right]);
        left++;
    }
    swap(&a[left], &a[pivot]);                                // bước 5
    return left;
}

/* Quick sort đệ quy: in cả mảng sau mỗi lần partition */
void quickSort(int a[], int n, int left, int right) {
    if (right - left <= 0) return;                            // base case: 0 hoặc 1 phần tử
    int pivotValue = a[right];
    int p = partition(a, left, right);
    partitions++;
    printf("Pivot %d -> vi tri %d: ", pivotValue, p);
    printArray(a, n);
    quickSort(a, n, left, p - 1);
    quickSort(a, n, p + 1, right);
}

/* Binary search đệ quy trên a[low..high] (DSA07 Homework 02) */
int binarySearch(int a[], int low, int high, int value) {
    calls++;
    if (low > high) return -1;                                // base case: đoạn rỗng
    int mid = low + (high - low) / 2;
    if (a[mid] == value) return mid;                          // base case: tìm thấy
    if (a[mid] < value) return binarySearch(a, mid + 1, high, value);
    return binarySearch(a, low, mid - 1, value);
}

int main() {
    int a[SIZE], n, x;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    scanf("%d", &x);

    quickSort(a, n, 0, n - 1);
    printf("Sau khi sap xep: ");
    printArray(a, n);
    printf("So lan partition: %d\n", partitions);

    int pos = binarySearch(a, 0, n - 1, x);
    printf("Tim %d: vi tri %d, %d loi goi\n", x, pos, calls);
    return 0;
}
