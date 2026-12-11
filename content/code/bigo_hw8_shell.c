#include <stdio.h>

/* Thuật toán f của slide (shell sort), thêm bộ đếm theo từng vòng d:
   assigns: phép gán t = a[i] và a[j] = t
   shifts : phép dịch chuyển a[j] = a[j-d]  */
void f(int a[], int n) {
    int totalAssigns = 0, totalShifts = 0;
    for (int d = n / 2; d > 0; d /= 2) {
        int assigns = 0, shifts = 0;
        for (int i = d; i < n; i++) {
            int t = a[i];
            assigns++;
            int j;
            for (j = i; j >= d && a[j - d] > t; j -= d) {
                a[j] = a[j - d];
                shifts++;
            }
            a[j] = t;
            assigns++;
        }
        printf("d = %2d: assigns = %2d, shifts = %2d\n", d, assigns, shifts);
        totalAssigns += assigns;
        totalShifts += shifts;
    }
    printf("Tong: assigns = %d, shifts = %d\n", totalAssigns, totalShifts);
}

int main() {
    int a[] = {34, 29, 10, 3, 2, 44, 88, 1, 21, 12, 3, 18, 21, 23, 37, 17, 8, 9, 4, 0};
    int n = 20;
    f(a, n);
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
    return 0;
}
