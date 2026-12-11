#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define MAXPAIRS (N * (N - 1) / 2)      // số cặp tối đa = 45: giới hạn trên của shifts

/* Sinh n số nguyên ngẫu nhiên trong đoạn [min, max] */
void initializeArray(int arr[], int n, int min, int max) {
    for (int i = 0; i < n; i++) {
        arr[i] = min + rand() % (max - min + 1);
    }
}

/* Chép mảng src sang dst để hai thuật toán chạy trên cùng dữ liệu */
void copyArray(int dst[], int src[], int n) {
    for (int i = 0; i < n; i++) dst[i] = src[i];
}

/* Selection sort có đếm so sánh và hoán đổi */
void selectionSort(int arr[], int n, int *comps, int *swaps) {
    *comps = 0;
    *swaps = 0;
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
            (*swaps)++;
        }
    }
}

/* Insertion sort có đếm so sánh và dời phần tử */
void insertionSort(int arr[], int n, int *comps, int *shifts) {
    *comps = 0;
    *shifts = 0;
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0) {
            (*comps)++;                         // so sánh arr[j] > key
            if (arr[j] <= key) break;
            arr[j + 1] = arr[j];                // dời sang phải
            (*shifts)++;
            j--;
        }
        arr[j + 1] = key;
    }
}

/* Câu a: k lần sinh mảng a, tính số bước tổng trung bình của hai thuật toán.
   Số bước tổng = comps + swaps (selection), comps + shifts (insertion).
   freqSwaps, freqShifts: bảng tần số (chỉ dùng cho lần k lớn nhất ở câu b). */
void experiment(int k, int freqSwaps[], int freqShifts[]) {
    int a[N], b[N], c1, s1, c2, s2;
    long long selC = 0, selS = 0, insC = 0, insS = 0;

    for (int v = 0; v <= MAXPAIRS; v++) freqSwaps[v] = freqShifts[v] = 0;
    for (int t = 0; t < k; t++) {
        initializeArray(a, N, -1000, 1000);
        copyArray(b, a, N);
        selectionSort(a, N, &c1, &s1);
        insertionSort(b, N, &c2, &s2);
        selC += c1; selS += s1;
        insC += c2; insS += s2;
        freqSwaps[s1]++;
        freqShifts[s2]++;
    }
    printf("k = %6d | selection: comps %.2f, swaps %.2f, tong %.2f | insertion: comps %.2f, shifts %.2f, tong %.2f\n",
           k, (double)selC / k, (double)selS / k, (double)(selC + selS) / k,
           (double)insC / k, (double)insS / k, (double)(insC + insS) / k);
}

int main() {
    int freqSwaps[MAXPAIRS + 1], freqShifts[MAXPAIRS + 1];
    int ks[] = {100, 1000, 10000, 100000};
    srand((unsigned)time(NULL));

    /* Câu a */
    for (int t = 0; t < 4; t++) {
        experiment(ks[t], freqSwaps, freqShifts);
    }

    /* Câu b: bảng tần số của lần k = 100000 (lần chạy cuối) */
    printf("\nBang tan so (k = 100000)\n");
    printf("gia tri | swaps | shifts\n");
    for (int v = 0; v <= MAXPAIRS; v++) {
        if (freqSwaps[v] == 0 && freqShifts[v] == 0) continue;   // bỏ dòng toàn 0
        printf("%7d | %5d | %6d\n", v, freqSwaps[v], freqShifts[v]);
    }
    return 0;
}
