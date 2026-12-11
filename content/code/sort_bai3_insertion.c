#include <stdio.h>

/* In mảng trên một dòng (không xuống dòng) */
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf(" %d", arr[i]);
    }
}

/* Insertion sort tăng dần.
   Câu 1: in mảng sau từng bước.
   Câu 2: đếm comps (so sánh arr[j] > key) và shifts (dời arr[j] sang phải),
          in giá trị sau từng vòng và tổng cả quá trình. */
void insertionSort(int arr[], int n, int *comps, int *shifts) {
    int i, key, j;
    *comps = 0;
    *shifts = 0;
    for (i = 1; i < n; i++) {
        int c = 0, s = 0;                   // đếm riêng cho vòng i
        key = arr[i];                       // rút phần tử cần chèn ra
        j = i - 1;
        while (j >= 0) {
            c++;                            // so sánh arr[j] với key
            if (arr[j] <= key) break;       // đã tìm được chỗ chèn
            arr[j + 1] = arr[j];            // dời arr[j] sang phải một ô
            s++;
            j--;
        }
        arr[j + 1] = key;                   // chèn key vào khoảng trống
        *comps += c;
        *shifts += s;
        printf("Buoc %d:", i);
        printArray(arr, n);
        printf("   (comps = %d, shifts = %d)\n", c, s);
    }
}

int main() {
    int n = 5;
    int arr[10] = {12, 11, 13, 5, 6};
    int comps, shifts;

    printf("Mang ban dau:");
    printArray(arr, n);
    printf("\n");
    insertionSort(arr, n, &comps, &shifts);
    printf("Mang sau khi sap xep:");
    printArray(arr, n);
    printf("\nTong: comps = %d, shifts = %d\n", comps, shifts);
    return 0;
}
