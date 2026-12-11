#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define SIZE 100

/* Chèn value vào mảng a tại chỉ số index (0 <= index <= n).
   n là con trỏ vì kích thước mảng tăng thêm 1. */
void insertArray(int a[], int *n, int value, int index) {
    if (*n >= SIZE) {                       // mảng đầy
        printf("Mang da day!\n");
        return;
    }
    if (index < 0 || index > *n) {          // chỉ số ngoài phạm vi
        printf("Chi so khong hop le!\n");
        return;
    }
    /* Dời a[index..n-1] sang phải 1 ô, bắt đầu TỪ CUỐI */
    for (int i = *n; i > index; i--) {
        a[i] = a[i - 1];
    }
    a[index] = value;                       // chèn vào ô vừa trống
    (*n)++;                                 // mảng có thêm 1 phần tử
}

/* In mảng trên một dòng */
void printArray(int a[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
}

int main() {
    int n, value, index;
    int a[SIZE];

    scanf("%d", &n);                        // kích thước mảng
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);                 // các phần tử
    }
    scanf("%d", &value);                    // giá trị cần chèn
    scanf("%d", &index);                    // chỉ số cần chèn

    insertArray(a, &n, value, index);
    printArray(a, n);
    return 0;
}
