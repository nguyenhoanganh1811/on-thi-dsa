#include <stdio.h>
#include <stdbool.h>

#define SIZE 100

/* Quy ước đếm giống chương 05: steps = comps (so sánh hai phần tử) + moves
   (hoán đổi với bubble / selection / quick, dời với insertion). */

/* Chép mảng src sang dst để ba thuật toán chạy trên cùng dữ liệu */
void copyArray(int dst[], int src[], int n) {
    for (int i = 0; i < n; i++) dst[i] = src[i];
}

/* Bubble sort có cờ dừng sớm. moves = số lần hoán đổi */
void bubbleSort(int arr[], int n, int *comps, int *moves) {
    *comps = 0;
    *moves = 0;
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            (*comps)++;
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                (*moves)++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

/* Selection sort. moves = số lần hoán đổi */
void selectionSort(int arr[], int n, int *comps, int *moves) {
    *comps = 0;
    *moves = 0;
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            (*comps)++;
            if (arr[j] < arr[minIndex]) minIndex = j;
        }
        if (minIndex != i) {
            int temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
            (*moves)++;
        }
    }
}

/* Insertion sort. moves = số lần dời phần tử (shifts) */
void insertionSort(int arr[], int n, int *comps, int *moves) {
    *comps = 0;
    *moves = 0;
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0) {
            (*comps)++;
            if (arr[j] <= key) break;
            arr[j + 1] = arr[j];
            (*moves)++;
            j--;
        }
        arr[j + 1] = key;
    }
}

/* Partition của Practice 1, đếm so sánh và hoán đổi (không đếm đổi một ô với chính nó) */
int partition(int a[], int left, int right, int *comps, int *moves) {
    int pivot = right;
    right -= 1;
    while (1) {
        while ((*comps)++, a[left] < a[pivot]) left++;
        while (right > left && ((*comps)++, a[right] > a[pivot])) right--;
        if (left >= right) break;
        int temp = a[left]; a[left] = a[right]; a[right] = temp;
        (*moves)++;
        left++;
    }
    if (left != pivot) {
        int temp = a[left]; a[left] = a[pivot]; a[pivot] = temp;
        (*moves)++;
    }
    return left;
}

/* Quick sort của Practice 2, cộng dồn comps và moves */
void quickSortCount(int a[], int left, int right, int *comps, int *moves) {
    if (right - left <= 0) return;
    int p = partition(a, left, right, comps, moves);
    quickSortCount(a, left, p - 1, comps, moves);
    quickSortCount(a, p + 1, right, comps, moves);
}

/* Chạy cả 4 thuật toán trên cùng một bộ dữ liệu và in một bảng */
void runAll(const char *name, int data[], int n) {
    int arr[SIZE], comps, moves;
    printf("%s (n = %d)\n", name, n);
    printf("  thuat toan | comps | moves | steps\n");

    copyArray(arr, data, n);
    bubbleSort(arr, n, &comps, &moves);
    printf("  bubble     | %5d | %5d | %5d\n", comps, moves, comps + moves);

    copyArray(arr, data, n);
    selectionSort(arr, n, &comps, &moves);
    printf("  selection  | %5d | %5d | %5d\n", comps, moves, comps + moves);

    copyArray(arr, data, n);
    insertionSort(arr, n, &comps, &moves);
    printf("  insertion  | %5d | %5d | %5d\n", comps, moves, comps + moves);

    copyArray(arr, data, n);
    comps = 0;
    moves = 0;
    quickSortCount(arr, 0, n - 1, &comps, &moves);
    printf("  quick      | %5d | %5d | %5d\n", comps, moves, comps + moves);
}

int main() {
    int a[] = {3, 2, 9, 7, 5};
    int b[] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    int c[] = {4, 3, 2, 6, 5, -3, 5, 7, -3, 1, -3, 5, 7, 9, 7, -5, 3, 2, 1, 2};
    int d[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 11, 17, 14, 15, 16, 13, 18, 19, 20};
    runAll("a. ngau nhien nho", a, 5);
    runAll("b. giam dan", b, 10);
    runAll("c. nhieu so trung", c, 20);
    runAll("d. gan nhu da tang dan", d, 20);
    return 0;
}
