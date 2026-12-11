#include <stdio.h>

#define SIZE 100

/* In n phần tử của mảng trên một dòng */
void printArray(int a[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
}

/* READ: đọc phần tử tại chỉ số index — chỉ 1 bước */
int readArray(int a[], int index) {
    return a[index];
}

/* SEARCH (linear search): so sánh key với từng phần tử từ trái sang.
   Trả về chỉ số đầu tiên bằng key, hoặc -1 nếu không có. */
int linearSearch(int a[], int n, int key) {
    for (int i = 0; i < n; i++) {
        if (a[i] == key) return i;   // tìm thấy: dừng ngay
    }
    return -1;                       // đã so sánh hết n phần tử
}

/* INSERT: chèn value vào chỉ số index (0 <= index <= n).
   n truyền bằng con trỏ vì mảng tăng thêm 1 phần tử. */
void insertArray(int a[], int *n, int value, int index) {
    if (*n >= SIZE || index < 0 || index > *n) return;   // không hợp lệ
    for (int i = *n; i > index; i--) {   // dời TỪ CUỐI VỀ sang phải 1 ô
        a[i] = a[i - 1];
    }
    a[index] = value;                    // đặt value vào ô vừa trống
    (*n)++;
}

/* DELETE: xóa phần tử tại chỉ số index (0 <= index < n). */
void deleteArray(int a[], int *n, int index) {
    if (index < 0 || index >= *n) return;           // không hợp lệ
    for (int i = index; i < *n - 1; i++) {   // dời TỪ TRÁI SANG lùi về 1 ô
        a[i] = a[i + 1];
    }
    (*n)--;                                  // bỏ ô cuối (giá trị dư)
}

int main() {
    int a[SIZE] = {1, 3, -8, 8, 2, 1, 2, 3};
    int n = 8;

    printf("a[3] = %d\n", readArray(a, 3));
    printf("Tim 8: chi so %d\n", linearSearch(a, n, 8));      // ví dụ 1 của slide
    printf("Tim 5: chi so %d\n", linearSearch(a, n, 5));

    int b[SIZE] = {1, 3, -8, 0, 2, 1, 2, 3};
    int m = 8;
    insertArray(b, &m, 8, 8);            // ví dụ 2.1: chèn 8 vào cuối
    printArray(b, m);

    int c[SIZE] = {1, 3, -8, 0, 2, 1, 2, 3};
    int k = 8;
    insertArray(c, &k, 8, 4);            // ví dụ 2.2: chèn 8 vào chỉ số 4
    printArray(c, k);

    deleteArray(c, &k, 4);               // xóa lại phần tử vừa chèn
    deleteArray(c, &k, 4);               // ví dụ DELETE: xóa chỉ số 4 của mảng gốc
    printArray(c, k);
    return 0;
}
