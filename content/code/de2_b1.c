#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define SIZE 100

/* In mảng trên một dòng */
void printArray(int a[], int n) {
    for (int i = 0; i < n; i++) printf(i ? " %d" : "%d", a[i]);
    printf("\n");
}

/* Bubble sort cải tiến: in mảng sau mỗi lượt, dừng sớm khi một lượt không có hoán đổi.
   Trả về tổng số lần hoán đổi. */
int bubbleSort(int a[], int n) {
    int swaps = 0;
    int unsortedUntil = n - 1;          // a[unsortedUntil+1 .. n-1] đã đúng chỗ
    for (int pass = 1; unsortedUntil > 0; pass++) {
        int swapped = 0;
        for (int i = 0; i < unsortedUntil; i++) {
            if (a[i] > a[i + 1]) {      // sai thứ tự -> đổi chỗ
                int t = a[i]; a[i] = a[i + 1]; a[i + 1] = t;
                swaps++;
                swapped = 1;
            }
        }
        printf("Luot %d: ", pass);
        printArray(a, n);
        if (!swapped) break;            // không đổi chỗ lần nào: mảng đã sắp xếp
        unsortedUntil--;                // phần tử lớn nhất đã "nổi" về cuối
    }
    return swaps;
}

/* Chèn x vào mảng tăng dần, giữ thứ tự (như DSA02).
   Tìm vị trí đầu tiên có a[i] > x, dời phần sau sang phải 1 ô. Trả về vị trí chèn. */
int insertOrdered(int a[], int *n, int x) {
    int pos = 0;
    while (pos < *n && a[pos] <= x) pos++;
    for (int i = *n; i > pos; i--) a[i] = a[i - 1];   // dời từ cuối về để không ghi đè
    a[pos] = x;
    (*n)++;
    return pos;
}

int main() {
    int a[SIZE], n, x;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    scanf("%d", &x);

    int swaps = bubbleSort(a, n);
    printf("Tong so lan hoan doi: %d\n", swaps);

    if (n >= SIZE) {
        printf("Mang day, khong chen duoc\n");
        return 0;
    }
    int pos = insertOrdered(a, &n, x);
    printf("Chen %d vao vi tri %d: ", x, pos);
    printArray(a, n);
    return 0;
}
