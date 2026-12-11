#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define SIZE 100

/* Linear search đệ quy: xét a[i], nếu chưa thấy thì tìm tiếp trong a[i+1..n-1].
   Hai BASE CASE: i == n (đã hết mảng, không thấy) và a[i] == x (tìm thấy). */
int linearSearch(int a[], int n, int x, int i) {
    if (i == n) return -1;
    if (a[i] == x) return i;
    return linearSearch(a, n, x, i + 1);
}

int main() {
    int a[SIZE], n, x;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    scanf("%d", &x);
    int pos = linearSearch(a, n, x, 0);        // bắt đầu từ i = 0
    if (pos == -1) printf("Not found!\n");
    else printf("%d\n", pos);
    return 0;
}
