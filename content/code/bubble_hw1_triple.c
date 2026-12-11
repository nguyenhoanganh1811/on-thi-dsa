#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdbool.h>

#define SIZE 100

/* Một phần tử là bộ ba số thực (a, b, c) */
struct Triple {
    double a, b, c;
};

/* Khóa so sánh: F(a, b, c) = a - 2b + 3c */
double F(struct Triple t) {
    return t.a - 2 * t.b + 3 * t.c;
}

/* Bubble sort theo quan hệ thứ tự: x <= y  <=>  F(x) <= F(y) */
void bubbleSortTriple(struct Triple arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            if (F(arr[j]) > F(arr[j + 1])) {      // chỉ thay đổi điều kiện so sánh
                struct Triple temp = arr[j];       // struct gán được nguyên khối
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

int main() {
    struct Triple arr[SIZE];
    int n;

    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%lf %lf %lf", &arr[i].a, &arr[i].b, &arr[i].c);
    }

    bubbleSortTriple(arr, n);
    for (int i = 0; i < n; i++) {
        printf("(%g, %g, %g)  F = %g\n", arr[i].a, arr[i].b, arr[i].c, F(arr[i]));
    }
    return 0;
}
