#include <stdio.h>

#define ROWS 3
#define COLS 4

/* In mảng 1 chiều trên một dòng */
void printArray(int a[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
}

/* In mảng 2 chiều dạng bảng: m hàng, mỗi hàng COLS cột */
void printMatrix(double a[][COLS], int m) {
    for (int i = 0; i < m; i++) {           // duyệt từng hàng
        for (int j = 0; j < COLS; j++) {    // duyệt từng cột trong hàng i
            printf("%5.1f", a[i][j]);
        }
        printf("\n");
    }
}

int main() {
    /* (a) Khai báo + khởi tạo mảng 1 chiều */
    int marks[5] = {70, 50, 20, 96, 49};

    /* (C1) Truy cập bằng chỉ số */
    int sum1 = marks[2] + marks[0];          // 20 + 70
    /* (C2) Truy cập bằng con trỏ: *(marks + i) chính là marks[i] */
    int sum2 = *marks + *(marks + 3);        // 70 + 96
    printf("sum1 = %d, sum2 = %d\n", sum1, sum2);

    /* (C3) Truy cập bằng vòng lặp */
    int b[5];
    for (int i = 0; i <= 4; i++) {
        b[i] = i;
    }
    printArray(b, 5);

    /* Mảng 2 chiều 3 x 4, giá trị điền theo từng hàng */
    double table[ROWS][COLS] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
    printMatrix(table, ROWS);
    printf("table[1][2] = %.1f\n", table[1][2]);   // hàng 1, cột 2
    return 0;
}
