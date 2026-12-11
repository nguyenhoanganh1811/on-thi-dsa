#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdbool.h>

#define SIZE 100

/* Bubble sort cho mảng số thực: chỉ khác bản số nguyên ở kiểu dữ liệu */
void bubbleSortFloat(double array[], int n) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            if (array[j] > array[j + 1]) {
                double temp = array[j];          // biến tạm cũng phải là double
                array[j] = array[j + 1];
                array[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

int main() {
    double array[SIZE];
    int n;

    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%lf", &array[i]);
    }

    bubbleSortFloat(array, n);
    for (int i = 0; i < n; i++) {
        printf("%g ", array[i]);
    }
    printf("\n");
    return 0;
}
