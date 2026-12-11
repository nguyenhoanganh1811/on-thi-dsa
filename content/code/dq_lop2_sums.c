#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

/* (1) S(n) = 1 + 1/2 + 1/3 + ... + 1/n
   BASE CASE n == 1: S(1) = 1. Trước đó: S(n) = S(n-1) + 1/n */
double S1(int n) {
    if (n == 1) return 1.0;
    return S1(n - 1) + 1.0 / n;               // 1.0 để chia số thực, 1/n sẽ ra 0
}

/* (2) S(n) = 1/2 + 1/4 + ... + 1/(2n)
   BASE CASE n == 1: S(1) = 1/2. Trước đó: S(n) = S(n-1) + 1/(2n) */
double S2(int n) {
    if (n == 1) return 0.5;
    return S2(n - 1) + 1.0 / (2 * n);
}

/* (3) S(n) = 1/2 + 2/3 + 3/4 + ... + n/(n+1)
   BASE CASE n == 1: S(1) = 1/2. Trước đó: S(n) = S(n-1) + n/(n+1) */
double S3(int n) {
    if (n == 1) return 0.5;
    return S3(n - 1) + (double)n / (n + 1);
}

/* (4) f(0) = 2, f(1) = 3, f(n) = 6*f(n-1) - 9*f(n-2)
   Có HAI base case vì công thức cần hai giá trị trước đó */
long long f(int n) {
    if (n == 0) return 2;
    if (n == 1) return 3;
    return 6 * f(n - 1) - 9 * f(n - 2);
}

int main() {
    int n;
    scanf("%d", &n);                           // n >= 1
    printf("S1(%d) = %.6f\n", n, S1(n));
    printf("S2(%d) = %.6f\n", n, S2(n));
    printf("S3(%d) = %.6f\n", n, S3(n));
    printf("f(%d) = %lld\n", n, f(n));
    return 0;
}
