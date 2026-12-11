#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define SIZE 100

/* Binary search đệ quy trên mảng tăng dần, tìm trong đoạn [lowerBound, upperBound].
   BASE CASE: đoạn rỗng (lowerBound > upperBound) -> không thấy; a[midPoint] == value -> thấy.
   Trước đó: gọi lại trên MỘT nửa -> mỗi lần đoạn tìm giảm một nửa. */
int binarySearch(int a[], int value, int lowerBound, int upperBound) {
    if (lowerBound > upperBound) return -1;
    int midPoint = lowerBound + (upperBound - lowerBound) / 2;
    if (a[midPoint] == value) return midPoint;
    if (a[midPoint] < value)
        return binarySearch(a, value, midPoint + 1, upperBound);   // bỏ nửa trái
    return binarySearch(a, value, lowerBound, midPoint - 1);       // bỏ nửa phải
}

int main() {
    int a[SIZE], n, value;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    scanf("%d", &value);
    int pos = binarySearch(a, value, 0, n - 1);
    if (pos == -1) printf("Not found!\n");
    else printf("%d\n", pos);
    return 0;
}
