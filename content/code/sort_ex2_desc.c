#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define N 10

/* Sinh n số nguyên ngẫu nhiên trong đoạn [min, max] */
void initializeArray(int arr[], int n, int min, int max) {
    for (int i = 0; i < n; i++) {
        arr[i] = min + rand() % (max - min + 1);
    }
}

/* In mảng trên một dòng */
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

/* Chép mảng src sang dst */
void copyArray(int dst[], int src[], int n) {
    for (int i = 0; i < n; i++) dst[i] = src[i];
}

/* Kiểm tra mảng đã giảm dần chưa */
bool isDescending(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        if (arr[i] < arr[i + 1]) return false;
    }
    return true;
}

/* Bubble sort giảm dần: đổi '>' thành '<'.
   Mỗi lượt đẩy phần tử NHỎ NHẤT của phần chưa xếp về cuối. */
void bubbleSortDesc(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] < arr[j + 1]) {          // cặp đang tăng → sai thứ tự giảm dần
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

/* Selection sort giảm dần: tìm phần tử LỚN NHẤT (maxIndex) thay vì nhỏ nhất */
void selectionSortDesc(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int maxIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] > arr[maxIndex]) maxIndex = j;
        }
        if (maxIndex != i) {
            int temp = arr[i];
            arr[i] = arr[maxIndex];
            arr[maxIndex] = temp;
        }
    }
}

/* Insertion sort giảm dần: dời các phần tử NHỎ HƠN key sang phải */
void insertionSortDesc(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] < key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

/* Chạy cả ba thuật toán trên cùng một mảng data và in kết quả */
void runAll(int data[], int n) {
    int arr[N];
    printf("Mang goc : ");
    printArray(data, n);

    copyArray(arr, data, n);
    bubbleSortDesc(arr, n);
    printf("bubble   : ");
    printArray(arr, n);

    copyArray(arr, data, n);
    selectionSortDesc(arr, n);
    printf("selection: ");
    printArray(arr, n);

    copyArray(arr, data, n);
    insertionSortDesc(arr, n);
    printf("insertion: ");
    printArray(arr, n);
    printf("Giam dan: %s\n\n", isDescending(arr, n) ? "co" : "khong");
}

int main() {
    int fixed[N] = {3, 1, 8, 2, 6, 5, 3, 9, 1, 0};
    int data[N];

    runAll(fixed, N);                   // mảng cố định để đối chiếu

    srand((unsigned)time(NULL));
    initializeArray(data, N, -100, 100);
    runAll(data, N);                    // mảng ngẫu nhiên n = 10 theo đề
    return 0;
}
