#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10            // kích thước mảng cố định
#define MINV -1000
#define MAXV 1000

/* Sinh n số nguyên ngẫu nhiên trong đoạn [min, max] */
void initializeArray(int arr[], int n, int min, int max) {
    for (int i = 0; i < n; i++) {
        arr[i] = min + rand() % (max - min + 1);
    }
}

/* Linear search có đếm số bước SO SÁNH arr[i] == value.
   *comps nhận số lần so sánh của lần tìm này. */
void linearSearch(int arr[], int n, int value, int *comps) {
    *comps = 0;
    for (int i = 0; i < n; i++) {
        (*comps)++;                     // mỗi lần xét arr[i] là 1 phép so sánh
        if (arr[i] == value) return;    // tìm thấy: dừng
    }
}

/* Làm thí nghiệm k lần, in bảng tần số và trung bình cộng số bước */
void experiment(int k) {
    int arr[N];
    int freq[N + 1] = {0};              // freq[c] = số lần thí nghiệm tốn c phép so sánh
    long long total = 0;

    for (int t = 0; t < k; t++) {
        initializeArray(arr, N, MINV, MAXV);
        int value = arr[rand() % N];    // value là một phần tử có sẵn, chỉ số ngẫu nhiên
        int comps;
        linearSearch(arr, N, value, &comps);
        freq[comps]++;
        total += comps;
    }

    printf("=== k = %d ===\n", k);
    printf("comps | so lan | tan suat\n");
    for (int c = 1; c <= N; c++) {
        printf("%5d | %6d | %6.2f%%\n", c, freq[c], 100.0 * freq[c] / k);
    }
    printf("Trung binh (k = %d): %.2f\n\n", k, (double)total / k);
}

int main() {
    srand((unsigned)time(NULL));
    experiment(100);
    experiment(1000);
    experiment(10000);
    return 0;
}
