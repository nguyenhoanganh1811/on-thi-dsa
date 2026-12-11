#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define SIZE 100

/* Insertion sort tăng dần.
   *comps = số lần so sánh hai phần tử, *moves = số lần dời phần tử (quy ước chương 05) */
void insertionSort(int a[], int n, int *comps, int *moves) {
    *comps = 0;
    *moves = 0;
    for (int i = 1; i < n; i++) {
        int key = a[i];                 // phần tử cần chèn vào đoạn đã sắp xếp a[0..i-1]
        int j = i - 1;
        while (j >= 0) {
            (*comps)++;
            if (a[j] <= key) break;     // đã tới chỗ đúng
            a[j + 1] = a[j];            // dời phần tử lớn hơn sang phải
            (*moves)++;
            j--;
        }
        a[j + 1] = key;
    }
}

/* Binary search trên mảng tăng dần (tên biến theo slide DSA02).
   Trả về chỉ số của value hoặc -1; *steps = số lượt lặp */
int binarySearch(int array[], int n, int value, int *steps) {
    int lowerBound = 0, upperBound = n - 1;
    *steps = 0;
    while (lowerBound <= upperBound) {
        (*steps)++;
        int midPoint = lowerBound + (upperBound - lowerBound) / 2;
        if (array[midPoint] == value) return midPoint;
        if (array[midPoint] < value) lowerBound = midPoint + 1;   // bỏ nửa trái
        else upperBound = midPoint - 1;                          // bỏ nửa phải
    }
    return -1;
}

/* In mảng trên một dòng */
void printArray(int a[], int n) {
    for (int i = 0; i < n; i++) printf(i ? " %d" : "%d", a[i]);
    printf("\n");
}

int main() {
    int a[SIZE], n, q, comps, moves;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);

    insertionSort(a, n, &comps, &moves);                    // câu a
    printf("Mang sau khi sap xep: ");
    printArray(a, n);
    printf("So sanh: %d, doi cho: %d\n", comps, moves);

    scanf("%d", &q);                                        // câu b
    for (int k = 0; k < q; k++) {
        int value, steps;
        scanf("%d", &value);
        int pos = binarySearch(a, n, value, &steps);
        if (pos >= 0) printf("Tim %d: vi tri %d, %d buoc\n", value, pos, steps);
        else printf("Tim %d: khong co (-1), %d buoc\n", value, steps);
    }
    return 0;
}
