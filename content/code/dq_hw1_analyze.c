#include <stdio.h>

/* ===== 01. f(n) = 2 * f(n-1), f(1) = 1  ->  f(n) = 2^(n-1) ===== */
int f(int n) {
    if (n == 1)
        return 1;
    return f(n - 1) * 2;
}
/* Không đệ quy: bắt đầu từ base case, nhân 2 thêm (n - 1) lần */
int fLoop(int n) {
    int result = 1;
    for (int i = 2; i <= n; i++) result *= 2;
    return result;
}

/* ===== 02. g(n) = n*n + g(n-1), g(1) = 1  ->  1^2 + 2^2 + ... + n^2 ===== */
float g(int n) {
    if (n == 1)
        return 1.0f;
    return n * n + g(n - 1);
}
float gLoop(int n) {
    float result = 1.0f;
    for (int i = 2; i <= n; i++) result += (float)(i * i);
    return result;
}

/* ===== 03. F(n) = F(n-1) + F(n-2), F(1) = F(2) = 1  ->  dãy Fibonacci ===== */
int F(int n) {
    if (n == 1) return 1;
    if (n == 2) return 1;
    return F(n - 1) + F(n - 2);
}
/* Không đệ quy: chỉ cần nhớ hai số liền trước */
int FLoop(int n) {
    int prev = 1, cur = 1;                     // F(1), F(2)
    for (int i = 3; i <= n; i++) {
        int next = prev + cur;
        prev = cur;
        cur = next;
    }
    return cur;
}

/* ===== 04. P(n) = P(n-1) * P(n-3), P(0) = 1, P(1) = 2, P(2) = 3 ===== */
int P(int n) {
    if (n == 0) return 1;
    if (n == 1) return 2;
    if (n == 2) return 3;
    return P(n - 1) * P(n - 3);
}
/* Không đệ quy: nhớ ba giá trị liền trước p3 = P(i-3), p2 = P(i-2), p1 = P(i-1) */
int PLoop(int n) {
    if (n == 0) return 1;
    if (n == 1) return 2;
    if (n == 2) return 3;
    int p3 = 1, p2 = 2, p1 = 3;
    for (int i = 3; i <= n; i++) {
        int next = p1 * p3;
        p3 = p2;
        p2 = p1;
        p1 = next;
    }
    return p1;
}

int main() {
    printf(" n | f(n) loop |   g(n)   loop  | F(n) loop |  P(n)   loop\n");
    for (int n = 1; n <= 8; n++) {
        printf("%2d | %4d %4d | %6.1f %6.1f | %4d %4d | %6d %6d\n",
               n, f(n), fLoop(n), g(n), gLoop(n), F(n), FLoop(n), P(n), PLoop(n));
    }
    return 0;
}
