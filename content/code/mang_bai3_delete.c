#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define SIZE 100

/* Xóa phần tử tại chỉ số index (0 <= index < n) của mảng a.
   n là con trỏ vì kích thước mảng giảm đi 1. */
void deleteArray(int a[], int *n, int index) {
    if (index < 0 || index >= *n) {          // chỉ số ngoài phạm vi
        printf("Chi so khong hop le!\n");
        return;
    }
    /* Gán đè: a[index] = a[index+1], ..., a[n-2] = a[n-1] */
    for (int i = index; i < *n - 1; i++) {
        a[i] = a[i + 1];
    }
    (*n)--;                                  // bỏ phần tử dư ở cuối
}

int main() {
    int a[SIZE];
    int n, index;

    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
    }
    scanf("%d", &index);

    deleteArray(a, &n, index);
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
    return 0;
}
