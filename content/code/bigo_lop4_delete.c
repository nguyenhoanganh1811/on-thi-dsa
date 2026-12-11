#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define MINV -1000
#define MAXV 1000

/* Sinh n số nguyên ngẫu nhiên trong đoạn [min, max] */
void initializeArray(int arr[], int n, int min, int max) {
    for (int i = 0; i < n; i++) {
        arr[i] = min + rand() % (max - min + 1);
    }
}

/* Hàm delete của slide, thêm *assignment đếm số phép GÁN arr[i] = arr[i + 1].
   (Slide đặt tên "delete"; ở đây dùng deleteArray vì "delete" là từ khóa của C++,
   file .cpp trên Visual Studio sẽ không biên dịch được.) */
void deleteArray(int arr[], int *n, int index, int *assignment) {
    *assignment = 0;
    if (index < 0 || index > *n - 1) return;
    for (int i = index; i < *n - 1; i++) {
        arr[i] = arr[i + 1];
        (*assignment)++;
    }
    (*n)--;
}

/* Thí nghiệm k lần: mỗi lần sinh mảng mới, xóa tại chỉ số ngẫu nhiên 0..n-1 */
void experiment(int k) {
    int arr[N];
    int freq[N] = {0};
    long long total = 0;

    for (int t = 0; t < k; t++) {
        int n = N;
        initializeArray(arr, n, MINV, MAXV);
        int index = rand() % N;
        int assignment;
        deleteArray(arr, &n, index, &assignment);
        freq[assignment]++;
        total += assignment;
    }

    printf("=== k = %d ===\n", k);
    printf("gan | so lan | tan suat\n");
    for (int c = 0; c <= N - 1; c++) {      // index = 9 → 0 phép gán, index = 0 → 9
        printf("%3d | %6d | %6.2f%%\n", c, freq[c], 100.0 * freq[c] / k);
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
