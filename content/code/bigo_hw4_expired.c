#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

/* Bộ đếm cho một cách làm */
struct Counter {
    long long comps;    // số phép so sánh
    long long assigns;  // số phép gán vào phần tử mảng
};

/* Sinh n năm ngẫu nhiên trong [1998, 2023] */
void initializeYears(int arr[], int n) {
    for (int i = 0; i < n; i++) arr[i] = 1998 + rand() % 26;
}

/* Xóa phần tử tại index, đếm phép gán */
void deleteAt(int arr[], int *n, int index, struct Counter *c) {
    for (int i = index; i < *n - 1; i++) {
        arr[i] = arr[i + 1];
        c->assigns++;
    }
    (*n)--;
}

/* caseA: xét từng năm, năm nào >= k thì delete ngay */
void caseA(int arr[], int *n, int k, struct Counter *c) {
    int i = 0;
    while (i < *n) {
        c->comps++;
        if (arr[i] >= k) deleteAt(arr, n, i, c);   // không tăng i: phần tử mới dời vào chỗ i
        else i++;
    }
}

/* caseB: sắp xếp tăng dần (bubble sort), rồi bỏ mọi năm >= k ở cuối */
void caseB(int arr[], int *n, int k, struct Counter *c) {
    for (int i = 0; i < *n; i++) {
        for (int j = *n - 1; j > i; j--) {
            c->comps++;
            if (arr[j - 1] > arr[j]) {             // swap = 3 phép gán
                int t = arr[j - 1];
                arr[j - 1] = arr[j];
                arr[j] = t;
                c->assigns += 3;
            }
        }
    }
    int m = 0;                                      // tìm năm đầu tiên >= k
    while (m < *n) {
        c->comps++;
        if (arr[m] >= k) break;
        m++;
    }
    *n = m;                                         // "xóa" phần đuôi: chỉ cần giảm n
}

int main() {
    int a[SIZE], b[SIZE];
    int n = 100, k = 2016, runs = 1000;
    struct Counter A = {0, 0}, B = {0, 0};
    int same = 1;
    srand((unsigned)time(NULL));

    for (int t = 0; t < runs; t++) {
        initializeYears(a, n);
        for (int i = 0; i < n; i++) b[i] = a[i];    // hai cách chạy trên cùng dữ liệu
        int na = n, nb = n;
        caseA(a, &na, k, &A);
        caseB(b, &nb, k, &B);
        if (na != nb) same = 0;                     // phải còn lại cùng số năm
    }
    printf("Hai cach con lai cung so nam: %s\n", same ? "co" : "khong");
    printf("caseA: so sanh TB = %.1f, gan TB = %.1f\n", (double)A.comps / runs, (double)A.assigns / runs);
    printf("caseB: so sanh TB = %.1f, gan TB = %.1f\n", (double)B.comps / runs, (double)B.assigns / runs);
    return 0;
}
