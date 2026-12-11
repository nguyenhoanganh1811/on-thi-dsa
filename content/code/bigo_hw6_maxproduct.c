#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 4

/* Tích lớn nhất giữa 2 phần tử.
   *steps  : số lần tính tích product (trong vòng lặp)
   *assigns: số lần cập nhật max = product */
int maxProduct(int a[], int n, int *steps, int *assigns) {
    int max = a[0] * a[1];                 // giả định ban đầu: tích 2 phần tử đầu
    *steps = 0;
    *assigns = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {  // ghép a[i] với mọi phần tử phía sau
            int product = a[i] * a[j];
            (*steps)++;
            if (product > max) {
                max = product;
                (*assigns)++;
            }
        }
    }
    return max;
}

int main() {
    /* Yêu cầu 1: ví dụ của slide và số steps theo N */
    int demo[] = {4, 1, 3, 2};
    int steps, assigns;
    int best = maxProduct(demo, 4, &steps, &assigns);   // gọi hàm trước, rồi mới in steps
    printf("Vi du [4, 1, 3, 2]: max = %d, steps = %d\n", best, steps);
    int big[50];
    for (int i = 0; i < 50; i++) big[i] = i + 1;
    for (int n = 10; n <= 50; n += 20) {
        maxProduct(big, n, &steps, &assigns);
        printf("N = %d: steps = %d = N(N-1)/2\n", n, steps);
    }

    /* Yêu cầu 2: 10000 lần, mảng 4 phần tử ngẫu nhiên trong [1, 100] */
    int a[N], freq[N * (N - 1) / 2 + 1] = {0};
    long long total = 0;
    srand((unsigned)time(NULL));
    for (int t = 0; t < 10000; t++) {
        for (int i = 0; i < N; i++) a[i] = 1 + rand() % 100;
        maxProduct(a, N, &steps, &assigns);
        freq[assigns]++;
        total += assigns;
    }
    printf("assigns | tan suat\n");
    for (int c = 0; c <= N * (N - 1) / 2; c++) {
        printf("%7d | %d\n", c, freq[c]);
    }
    printf("Trung binh assigns: %.3f\n", (double)total / 10000);
    return 0;
}
