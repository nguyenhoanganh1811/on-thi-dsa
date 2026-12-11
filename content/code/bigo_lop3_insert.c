#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define SIZE 20
#define MINV -1000
#define MAXV 1000

/* Sinh n số nguyên ngẫu nhiên trong đoạn [min, max] */
void initializeArray(int arr[], int n, int min, int max) {
    for (int i = 0; i < n; i++) {
        arr[i] = min + rand() % (max - min + 1);
    }
}

/* Hàm insert của slide (mục 2), thêm *assignment đếm số phép GÁN
   vào phần tử mảng: các lần dời arr[i] = arr[i-1] và lần gán arr[index] = value. */
void insert(int arr[], int *n, int value, int index, int *assignment) {
    *assignment = 0;
    if (index < 0 || index > *n) return;
    (*n)++;
    for (int i = *n - 1; i > index; i--) {
        arr[i] = arr[i - 1];
        (*assignment)++;
    }
    arr[index] = value;
    (*assignment)++;
}

/* Thí nghiệm k lần: mỗi lần sinh mảng mới, chèn value ngẫu nhiên vào chỉ số ngẫu nhiên 0..n-1 */
void experiment(int k) {
    int arr[SIZE];
    int freq[N + 2] = {0};
    long long total = 0;

    for (int t = 0; t < k; t++) {
        int n = N;
        initializeArray(arr, n, MINV, MAXV);
        int value = MINV + rand() % (MAXV - MINV + 1);
        int index = rand() % N;
        int assignment;
        insert(arr, &n, value, index, &assignment);
        freq[assignment]++;
        total += assignment;
    }

    printf("=== k = %d ===\n", k);
    printf("gan | so lan | tan suat\n");
    for (int c = 2; c <= N + 1; c++) {      // index = 9 → 2 phép gán, index = 0 → 11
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
