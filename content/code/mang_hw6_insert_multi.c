#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define SIZE 200

/* In số thực với tối đa 2 chữ số thập phân, bỏ số 0 thừa ở cuối
   nhưng giữ ít nhất 1 chữ số: 2.20 -> 2.2, 3.00 -> 3.0, 19.12 -> 19.12 */
void printReal(double x) {
    char buf[64];
    sprintf(buf, "%.2f", x);
    int len = 0;
    while (buf[len] != '\0') len++;
    if (buf[len - 1] == '0') buf[len - 1] = '\0';   // bỏ đúng 1 số 0 cuối
    printf("%s ", buf);
}

/* Chèn CÙNG LÚC: chỉ số của mọi số cần chèn đều tính theo mảng GỐC a.
   Cách làm: duyệt ngược từ chỉ số lớn nhất về 0, chèn các số có chỉ số đó.
   Chèn ở chỉ số lớn trước không làm lệch vị trí của các chỉ số nhỏ hơn. */
void insertAll(double a[], int *n, double val[], int pos[], int m) {
    for (int p = *n; p >= 0; p--) {              // chỉ số trong mảng gốc
        for (int j = m - 1; j >= 0; j--) {        // duyệt ngược để giữ thứ tự nhập khi trùng chỉ số
            if (pos[j] != p || *n >= SIZE) continue;
            for (int i = *n; i > p; i--) {        // dời phải 1 ô
                a[i] = a[i - 1];
            }
            a[p] = val[j];
            (*n)++;
        }
    }
}

int main() {
    double a[SIZE], val[SIZE];
    int pos[SIZE];
    int n, m;

    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%lf", &a[i]);
    }
    scanf("%d", &m);
    for (int j = 0; j < m; j++) {
        scanf("%lf %d", &val[j], &pos[j]);       // số cần chèn và chỉ số
    }

    insertAll(a, &n, val, pos, m);
    for (int i = 0; i < n; i++) {
        printReal(a[i]);
    }
    printf("\n");
    return 0;
}
