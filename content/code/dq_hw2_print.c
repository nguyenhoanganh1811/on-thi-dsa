#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define SIZE 100

/* In a[0..n-1] theo thứ tự đầu đến cuối.
   BASE CASE: n == 0 -> mảng rỗng, không in gì.
   Trước đó: in xong n - 1 phần tử đầu RỒI MỚI in a[n - 1]. */
void printArray(int a[], int n) {
    if (n == 0)
        return;
    printArray(a, n - 1);
    printf("%d ", a[n - 1]);
}

/* Đổi chỗ hai dòng trên: in a[n - 1] TRƯỚC rồi mới gọi đệ quy -> in ngược */
void printReverse(int a[], int n) {
    if (n == 0)
        return;
    printf("%d ", a[n - 1]);
    printReverse(a, n - 1);
}

int main() {
    int a[SIZE], n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    printArray(a, n);
    printf("\n");
    printReverse(a, n);
    printf("\n");
    return 0;
}
