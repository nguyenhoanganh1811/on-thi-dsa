#include <stdio.h>

/* Đếm số bước của 4 kiểu vòng lặp hay gặp, với kích thước đầu vào n */

/* O(1): không có vòng lặp phụ thuộc n */
long long constantSteps(int n) {
    (void)n;                 // n không ảnh hưởng số bước
    return 1;
}

/* O(log n): mỗi lần chia đôi n (giống binary search) */
long long logSteps(int n) {
    long long steps = 0;
    while (n > 1) {
        n /= 2;
        steps++;
    }
    return steps;
}

/* O(n): một vòng lặp chạy n lần (giống linear search) */
long long linearSteps(int n) {
    long long steps = 0;
    for (int i = 0; i < n; i++) {
        steps++;
    }
    return steps;
}

/* O(n^2): hai vòng lặp lồng nhau, mỗi vòng n lần */
long long quadraticSteps(int n) {
    long long steps = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            steps++;
        }
    }
    return steps;
}

int main() {
    int sizes[] = {8, 16, 1024, 4096};
    printf("%6s %6s %8s %8s %10s\n", "n", "O(1)", "O(logn)", "O(n)", "O(n^2)");
    for (int k = 0; k < 4; k++) {
        int n = sizes[k];
        printf("%6d %6lld %8lld %8lld %10lld\n", n, constantSteps(n), logSteps(n),
               linearSteps(n), quadraticSteps(n));
    }
    return 0;
}
