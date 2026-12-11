#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 100

/* Sinh n số nguyên ngẫu nhiên trong đoạn [min, max] */
void initializeArray(int array[], int n, int min, int max) {
    for (int i = 0; i < n; i++) {
        array[i] = min + rand() % (max - min + 1);
    }
}

/* In mảng trên một dòng */
void outputArray(int array[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

/* Sắp xếp tăng dần bằng bubble sort (có cờ dừng sớm) */
void bubbleSort(int array[], int n) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

/* Kiểm tra mảng đã tăng dần chưa */
bool isSorted(int array[], int n) {
    for (int i = 1; i < n; i++) {
        if (array[i - 1] > array[i]) return false;
    }
    return true;
}

int main() {
    int array[SIZE], n;

    scanf("%d", &n);                         // chỉ nhập kích thước, mảng sinh ngẫu nhiên
    srand((unsigned)time(NULL));
    initializeArray(array, n, -100, 100);
    printf("Truoc: ");
    outputArray(array, n);

    bubbleSort(array, n);
    printf("Sau:   ");
    outputArray(array, n);
    printf("Da sap xep tang dan: %s\n", isSorted(array, n) ? "co" : "khong");
    return 0;
}
