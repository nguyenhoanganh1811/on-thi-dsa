#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 200

/* Sinh n điểm thi ngẫu nhiên trong đoạn [0, 10] (làm tròn 0.25) */
void initializeScores(float arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = (rand() % 41) * 0.25f;
    }
}

/* Hoán đổi hai số thực */
void swapFloat(float *x, float *y) {
    float t = *x;
    *x = *y;
    *y = t;
}

/* Sắp xếp theo 3 bước của đề:
   Bước 1: duyệt i = 0 .. n-1
   Bước 2: tìm minIndex trong arr[i..n-1]
   Bước 3: swap arr[minIndex] và arr[i]
   *comparison đếm số phép so sánh giữa hai phần tử. */
void sort(float arr[], int n, long long *comparison) {
    *comparison = 0;
    for (int i = 0; i < n; i++) {
        int minI = i;
        for (int j = i + 1; j < n; j++) {
            (*comparison)++;
            if (arr[j] < arr[minI]) minI = j;
        }
        swapFloat(&arr[minI], &arr[i]);
    }
}

/* Kiểm tra mảng đã tăng dần chưa */
int isSorted(float arr[], int n) {
    for (int i = 1; i < n; i++) {
        if (arr[i - 1] > arr[i]) return 0;
    }
    return 1;
}

int main() {
    float arr[SIZE];
    long long comparison;
    srand((unsigned)time(NULL));

    /* Yêu cầu 1: mẫu n = 40 */
    initializeScores(arr, 40);
    sort(arr, 40, &comparison);
    printf("n = 40, da sap xep dung: %s\n", isSorted(arr, 40) ? "co" : "khong");
    for (int i = 0; i < 40; i++) printf("%.2f ", arr[i]);
    printf("\n");

    /* Yêu cầu 2: trung bình comparison với n = 40 qua 1000 lần */
    long long total = 0;
    for (int t = 0; t < 1000; t++) {
        initializeScores(arr, 40);
        sort(arr, 40, &comparison);
        total += comparison;
    }
    printf("Trung binh comparison (n = 40): %.2f\n", (double)total / 1000);

    /* Yêu cầu 3 (*): thay đổi n, xem comparison tăng thế nào */
    printf("%5s %12s %14s\n", "n", "comparison", "comparison/n^2");
    for (int n = 20; n <= 160; n *= 2) {
        initializeScores(arr, n);
        sort(arr, n, &comparison);
        printf("%5d %12lld %14.3f\n", n, comparison, (double)comparison / ((double)n * n));
    }
    return 0;
}
