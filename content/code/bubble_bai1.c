#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdbool.h>

#define SIZE 100

/* Nhập n số nguyên vào mảng */
void inputArray(int array[], int n) {
    for (int i = 0; i < n; i++) {
        scanf("%d", &array[i]);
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
    for (int i = 0; i < n - 1; i++) {           // tối đa n - 1 lượt
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {    // i phần tử cuối đã đúng chỗ
            if (array[j] > array[j + 1]) {
                int temp = array[j];             // hoán đổi array[j] và array[j+1]
                array[j] = array[j + 1];
                array[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) break;                     // không hoán đổi → đã sắp xếp
    }
}

int main() {
    int array[SIZE], n;

    scanf("%d", &n);            // dòng 1: kích thước mảng
    inputArray(array, n);       // dòng 2: mảng
    bubbleSort(array, n);
    outputArray(array, n);
    return 0;
}
