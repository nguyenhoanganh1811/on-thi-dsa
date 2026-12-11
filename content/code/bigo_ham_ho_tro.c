#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

/* Sinh n số nguyên ngẫu nhiên trong đoạn [min, max] */
void initializeArray(int arr[], int n, int min, int max) {
    for (int i = 0; i < n; i++) {
        arr[i] = min + rand() % (max - min + 1);   // rand() % k cho số trong [0, k-1]
    }
}

/* Đổi chỗ hai giá trị qua con trỏ */
void swap(int *x, int *y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}

/* Trung bình cộng các phần tử của mảng */
float average(int arr[], int n) {
    float sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return sum / n;
}

/* In mảng trên một dòng */
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[SIZE];
    int n = 10, min = -1000, max = 1000;

    srand((unsigned)time(NULL));         // mỗi lần chạy một bộ số khác nhau
    initializeArray(arr, n, min, max);   // sinh mảng
    printf("Mang ngau nhien: ");
    printArray(arr, n);

    int x = 3, y = 7;
    swap(&x, &y);
    printf("Sau swap: x = %d, y = %d\n", x, y);

    int b[4] = {1, 2, 3, 4};
    printf("Trung binh cua 1 2 3 4: %.2f\n", average(b, 4));
    return 0;
}
