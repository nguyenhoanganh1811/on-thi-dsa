#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define SIZE 100

/* Đổi chỗ hai số nguyên */
void swap(int *x, int *y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}

/* In đoạn a[from..to] trên một dòng */
void printRange(int a[], int from, int to) {
    for (int i = from; i <= to; i++) printf(i > from ? " %d" : "%d", a[i]);
    printf("\n");
}

/* Hàm partition của Practice 1 (pivot = phần tử cuối đoạn) */
int partition(int a[], int left, int right) {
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

/* Practice 2: quick sort đệ quy.
   BASE CASE: đoạn có 0 hoặc 1 phần tử (right - left <= 0) -> không làm gì.
   Còn lại: phân hoạch, in mảng con vừa phân hoạch, rồi sắp xếp hai mảng con hai bên pivot. */
void quickSort(int a[], int left, int right) {
    if (right - left <= 0)
        return;
    int pivotIndex = partition(a, left, right);
    printRange(a, left, right);                // mảng con quickSort đang thao tác
    quickSort(a, left, pivotIndex - 1);        // mảng con bên trái pivot
    quickSort(a, pivotIndex + 1, right);       // mảng con bên phải pivot
}

int main() {
    int a[SIZE], n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    quickSort(a, 0, n - 1);
    printf("\nMang sau khi sap xep:\n");
    printRange(a, 0, n - 1);
    return 0;
}
