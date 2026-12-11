#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define SIZE 100

/* Hàm của slide: tổng n phần tử đầu của mảng a.
   BASE CASE: n == 1 -> tổng chỉ có a[0].
   Trường hợp khác: tổng n phần tử = tổng (n - 1) phần tử đầu + a[n - 1]. */
int sum(int a[], int n) {
    if (n == 1)
        return a[0];
    return sum(a, n - 1) + a[n - 1];
}

int main() {
    int a[SIZE], n;
    scanf("%d", &n);                           // dòng 1: n (n >= 1)
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    printf("sum = %d\n", sum(a, n));
    return 0;
}
