#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

/* Sinh n số thực ngẫu nhiên trong đoạn [-2n, 2n] (bước 0.01) */
void initializeFloatArray(float arr[], int n) {
    for (int i = 0; i < n; i++) {
        int x = rand() % (400 * n + 1);          // 0 .. 400n
        arr[i] = (float)(x - 200 * n) / 100.0f;  // -2n .. 2n
    }
}

/* Trả về chỉ số NHỎ NHẤT của phần tử có giá trị nhỏ nhất.
   *comps đếm số phép so sánh arr[i] < arr[minI]. */
int minIndex(float arr[], int n, int *comps) {
    int minI = 0;
    *comps = 0;
    for (int i = 1; i < n; i++) {
        (*comps)++;
        if (arr[i] < arr[minI]) minI = i;   // dùng < (không phải <=) để giữ chỉ số nhỏ nhất
    }
    return minI;
}

/* Thí nghiệm `runs` lần với mảng n phần tử, in bảng tần số số phép so sánh */
void experiment(int n, int runs) {
    float arr[SIZE];
    int freq[SIZE] = {0};
    long long total = 0;
    for (int t = 0; t < runs; t++) {
        int comps;
        initializeFloatArray(arr, n);
        minIndex(arr, n, &comps);
        freq[comps]++;
        total += comps;
    }
    printf("=== %d lan chay, n = %d ===\n", runs, n);
    for (int c = 0; c < SIZE; c++) {
        if (freq[c] > 0) printf("comps = %d: %d lan\n", c, freq[c]);
    }
    printf("Trung binh: %.2f\n", (double)total / runs);
}

int main() {
    /* Ví dụ của slide */
    float demo[] = {8, 7, 3, 1, 2, 3, 2, 1, 9, 1, 2, 1};
    int comps;
    int idx = minIndex(demo, 12, &comps);   // gọi hàm trước, rồi mới in comps
    printf("minIndex = %d (comps = %d)\n", idx, comps);

    srand((unsigned)time(NULL));
    experiment(10, 100);
    experiment(10, 1000);
    return 0;
}
