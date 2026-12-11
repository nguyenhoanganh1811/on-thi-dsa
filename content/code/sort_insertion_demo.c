#include <stdio.h>

/* In mảng trên một dòng */
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

/* Insertion sort tăng dần.
   arr[0..i-1] là phần đã sắp xếp. Rút key = arr[i] ra,
   dời các phần tử lớn hơn key sang phải một ô, rồi chèn key vào khoảng trống. */
void insertionSort(int arr[], int n) {
    int i, key, j;
    for (i = 1; i < n; i++) {
        key = arr[i];                       // phần tử cần chèn
        j = i - 1;
        while (j >= 0 && arr[j] > key) {    // so sánh từ cuối phần đã sắp xếp về đầu
            arr[j + 1] = arr[j];            // dời sang phải
            j--;
        }
        arr[j + 1] = key;                   // chèn key vào khoảng trống
        printf("Buoc %d: ", i);
        printArray(arr, n);
    }
}

int main() {
    int arr[] = {4, 2, 7, 1, 3};
    int n = 5;
    insertionSort(arr, n);
    return 0;
}
