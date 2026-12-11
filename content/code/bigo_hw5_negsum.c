#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10

/* Tổng các giá trị âm. *assigns đếm số phép gán cộng dồn sum += a[i]. */
int negativeSum(int a[], int n, int *assigns) {
    int sum = 0;
    *assigns = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] < 0) {
            sum += a[i];
            (*assigns)++;
        }
    }
    return sum;
}

int main() {
    /* Ví dụ cố định để kiểm tra hàm */
    int demo[] = {-5, 3, -2, 0, 7, -1};
    int assigns;
    int sum = negativeSum(demo, 6, &assigns);   // gọi hàm trước, rồi mới in assigns
    printf("Vi du: tong am = %d, so phep gan = %d\n", sum, assigns);

    /* 1000 lần với mảng 10 phần tử ngẫu nhiên trong [-100, 100] */
    int a[N], freq[N + 1] = {0};
    long long total = 0;
    srand((unsigned)time(NULL));
    for (int t = 0; t < 1000; t++) {
        for (int i = 0; i < N; i++) a[i] = -100 + rand() % 201;
        negativeSum(a, N, &assigns);
        freq[assigns]++;
        total += assigns;
    }
    printf("so phep gan | tan suat\n");
    for (int c = 0; c <= N; c++) {
        printf("%11d | %d\n", c, freq[c]);
    }
    printf("Trung binh: %.3f\n", (double)total / 1000);
    return 0;
}
