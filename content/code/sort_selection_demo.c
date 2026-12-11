#include <stdio.h>

/* In mảng trên một dòng */
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

/* Selection sort tăng dần.
   Lượt i: tìm chỉ số phần tử nhỏ nhất trong arr[i..n-1],
   rồi đổi nó về vị trí i. Sau lượt i, arr[0..i] đã đúng chỗ. */
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;                       // tạm coi arr[i] là nhỏ nhất
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {       // gặp phần tử nhỏ hơn → ghi nhớ chỉ số
                minIndex = j;
            }
        }
        if (minIndex != i) {                    // chỉ hoán đổi khi cần
            int temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
        }
        printf("Sau luot %d: ", i + 1);
        printArray(arr, n);
    }
}

int main() {
    int arr[] = {4, 2, 7, 1, 3};
    int n = 5;
    selectionSort(arr, n);
    return 0;
}
