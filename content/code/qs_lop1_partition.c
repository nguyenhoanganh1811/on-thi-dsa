#include <stdio.h>

#define SIZE 100

/* Đổi chỗ hai số nguyên */
void swap(int *x, int *y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}

/* In đoạn a[from..to] trên một dòng */
void printRange(int a[], int from, int to) {
    for (int i = from; i <= to; i++) printf("%d ", a[i]);
    printf("\n");
}

/* Practice 1: phân hoạch a[left..right] với pivot là phần tử cuối a[right].
   Sau khi chạy: mọi phần tử bên trái vị trí trả về <= pivot, bên phải >= pivot. */
int partition(int a[], int left, int right) {
    int pivot = right;                         // chỉ số của pivot (khung của slide)
    right -= 1;
    while (1) {
        /* Bước 1: left đi sang phải tới khi gặp giá trị >= pivot */
        while (a[left] < a[pivot]) left++;
        /* Bước 2: right đi sang trái tới khi gặp giá trị <= pivot
           (right > left: không cho right chạy ra ngoài đoạn khi pivot nhỏ nhất) */
        while (right > left && a[right] > a[pivot]) right--;
        /* Bước 4: dừng khi left trùng right hoặc nằm bên phải right */
        if (left >= right) break;
        /* Bước 3: left < right -> đổi chỗ hai giá trị, rồi đi tiếp */
        swap(&a[left], &a[right]);
        left++;
    }
    /* Bước 5: đưa pivot về đúng vị trí left */
    swap(&a[left], &a[pivot]);
    return left;
}

/* Câu 3: quick sort có in trạng thái cả mảng sau MỖI lần gọi partition */
void quickSortTrace(int a[], int n, int left, int right, int *calls) {
    if (right - left <= 0) return;             // đoạn 0 hoặc 1 phần tử: đã đúng thứ tự
    int p = partition(a, left, right);
    (*calls)++;
    printf("  Lan %d (doan [%d..%d], pivot = %d): ", *calls, left, right, a[p]);
    printRange(a, 0, n - 1);
    quickSortTrace(a, n, left, p - 1, calls);
    quickSortTrace(a, n, p + 1, right, calls);
}

int main() {
    int tests[3][SIZE] = {{1, 3, 7, 8, 5}, {0, 2, 3, 9, 5, 6, 8, 4}, {8, 7, 6, 5, 4, 3, 2, 1}};
    int sizes[3] = {5, 8, 8};
    char names[3] = {'a', 'b', 'c'};

    /* Câu 2: thử partition một lần trên từng mảng */
    for (int t = 0; t < 3; t++) {
        printf("%c. ", names[t]);
        printRange(tests[t], 0, sizes[t] - 1);
        int p = partition(tests[t], 0, sizes[t] - 1);
        printf("   -> ");
        printRange(tests[t], 0, sizes[t] - 1);
        printf("   tra ve left = %d\n", p);
    }

    /* Câu 3: mảng c sau lần partition đầu, gọi tiếp cho tới khi tăng dần */
    int c[SIZE] = {8, 7, 6, 5, 4, 3, 2, 1};
    int calls = 0;
    printf("Cau 3 - mang c:\n");
    quickSortTrace(c, 8, 0, 7, &calls);
    printf("Tong so lan goi partition: %d (them %d lan sau lan dau)\n", calls, calls - 1);
    return 0;
}
