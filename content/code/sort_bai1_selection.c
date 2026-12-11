#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 100

/* Nhập n số nguyên vào mảng */
void inputArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }
}

/* In mảng trên một dòng */
void outputArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

/* Sinh n số nguyên ngẫu nhiên trong đoạn [min, max] */
void initializeArray(int arr[], int n, int min, int max) {
    for (int i = 0; i < n; i++) {
        arr[i] = min + rand() % (max - min + 1);
    }
}

/* Kiểm tra mảng đã tăng dần chưa (dùng để tự kiểm tra kết quả) */
bool isSorted(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        if (arr[i] > arr[i + 1]) return false;
    }
    return true;
}

/* Câu 1: sắp xếp tăng dần bằng selection sort */
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;                       // chỉ số phần tử nhỏ nhất của arr[i..n-1]
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) minIndex = j;
        }
        if (minIndex != i) {                    // đưa phần tử nhỏ nhất về vị trí i
            int temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
        }
    }
}

int main() {
    int arr[SIZE], n;

    /* Kiểm tra với mảng nhập từ bàn phím: dòng 1 là n, dòng 2 là mảng */
    scanf("%d", &n);
    inputArray(arr, n);
    selectionSort(arr, n);
    outputArray(arr, n);

    /* Câu 2: kiểm tra với mảng ngẫu nhiên n = 10 */
    srand((unsigned)time(NULL));
    n = 10;
    initializeArray(arr, n, -100, 100);
    printf("Ngau nhien: ");
    outputArray(arr, n);
    selectionSort(arr, n);
    printf("Sau khi xep: ");
    outputArray(arr, n);
    printf("Da sap xep tang dan: %s\n", isSorted(arr, n) ? "co" : "khong");
    return 0;
}
