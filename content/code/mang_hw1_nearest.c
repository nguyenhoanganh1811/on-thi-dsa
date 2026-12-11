#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define SIZE 100

/* Giá trị tuyệt đối của số thực (tự viết, không cần math.h) */
double absValue(double x) {
    return x < 0 ? -x : x;
}

/* Trả về chỉ số của phần tử gần m nhất.
   Nếu có nhiều phần tử cách đều m, lấy phần tử xuất hiện trước. */
int findNearest(double a[], int n, int m) {
    int best = 0;
    for (int i = 1; i < n; i++) {
        if (absValue(a[i] - m) < absValue(a[best] - m)) {
            best = i;                        // gặp phần tử gần hơn → cập nhật
        }
    }
    return best;
}

int main() {
    int n, m;
    double a[SIZE];

    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%lf", &a[i]);                 // số thực double dùng %lf
    }
    scanf("%d", &m);

    int idx = findNearest(a, n, m);
    printf("%g at index %d nearest to %d\n", a[idx], idx, m);
    return 0;
}
