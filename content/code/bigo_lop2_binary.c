#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define MINV -1000

/* Binary search chỉ dùng được trên mảng TĂNG DẦN.
   Sinh mảng tăng dần ngẫu nhiên: mỗi phần tử lớn hơn phần tử trước 1..200,
   phần tử đầu từ -1000 → mọi giá trị vẫn nằm trong [-1000, 1000]. */
void initializeSortedArray(int arr[], int n) {
    arr[0] = MINV + rand() % 200;
    for (int i = 1; i < n; i++) {
        arr[i] = arr[i - 1] + 1 + rand() % 200;
    }
}

/* Binary search có đếm số vòng lặp LOOPS */
void binarySearch(int arr[], int n, int value, int *loops) {
    int lower_bound = 0, upper_bound = n - 1;
    *loops = 0;
    while (lower_bound <= upper_bound) {
        (*loops)++;                                      // thêm 1 vòng lặp
        int midpoint = (upper_bound + lower_bound) / 2;
        if (value < arr[midpoint]) upper_bound = midpoint - 1;
        else if (value > arr[midpoint]) lower_bound = midpoint + 1;
        else return;                                     // tìm thấy
    }
}

/* Thí nghiệm k lần, in bảng tần số và trung bình số vòng lặp */
void experiment(int k) {
    int arr[N];
    int freq[N + 1] = {0};
    long long total = 0;

    for (int t = 0; t < k; t++) {
        initializeSortedArray(arr, N);
        int value = arr[rand() % N];      // value có trong mảng
        int loops;
        binarySearch(arr, N, value, &loops);
        freq[loops]++;
        total += loops;
    }

    printf("=== k = %d ===\n", k);
    printf("loops | so lan | tan suat\n");
    for (int c = 1; c <= 4; c++) {        // n = 10 thì tối đa 4 vòng lặp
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
