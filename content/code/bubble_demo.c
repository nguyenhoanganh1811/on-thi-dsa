#include <stdio.h>
#include <stdbool.h>

/* In mảng trên một dòng */
void printArray(int array[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

/* Đổi chỗ hai giá trị qua con trỏ */
void swap(int *x, int *y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}

/* Bubble sort tăng dần, có cờ dừng sớm.
   Sau lượt thứ k, k phần tử lớn nhất đã nằm đúng chỗ ở cuối mảng. */
void bubbleSort(int array[], int n) {
    int unsortedUntil = n - 1;          // a[0..unsortedUntil] còn chưa chắc đúng chỗ
    bool sorted = false;
    int pass = 0;

    while (!sorted) {
        sorted = true;                  // giả sử lượt này không cần hoán đổi
        for (int j = 0; j < unsortedUntil; j++) {
            if (array[j] > array[j + 1]) {        // cặp kề nhau sai thứ tự
                swap(&array[j], &array[j + 1]);
                sorted = false;                   // có hoán đổi → chưa chắc xong
            }
        }
        unsortedUntil--;                // phần tử lớn nhất đã "nổi" về cuối
        pass++;
        printf("Sau luot %d: ", pass);
        printArray(array, n);
    }
}

int main() {
    int array[] = {4, 2, 7, 1, 3};
    int n = 5;
    bubbleSort(array, n);
    return 0;
}
