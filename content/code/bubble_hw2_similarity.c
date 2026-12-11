#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 200

/* Đếm bước: so sánh giữa hai phần tử + phép gán vào phần tử mảng */
struct Steps {
    long long comps, assigns;
};

/* In mảng trên một dòng */
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
}

/* Xóa phần tử tại index (dời trái), đếm phép gán */
void deleteAt(int arr[], int *n, int index, struct Steps *s) {
    for (int i = index; i < *n - 1; i++) {
        arr[i] = arr[i + 1];
        s->assigns++;
    }
    (*n)--;
}

/* Phương án 1: với mỗi arr[i], linear search các phần tử phía sau,
   gặp phần tử trùng thì xóa ngay. Giữ nguyên thứ tự xuất hiện đầu tiên. */
void removeDupLinear(int arr[], int *n, struct Steps *s) {
    for (int i = 0; i < *n; i++) {
        int j = i + 1;
        while (j < *n) {
            s->comps++;
            if (arr[j] == arr[i]) deleteAt(arr, n, j, s);   // không tăng j sau khi xóa
            else j++;
        }
    }
}

/* Phương án 2: bubble sort tăng dần, rồi các phần tử trùng nằm liền nhau;
   duyệt một lượt, chỉ giữ phần tử khác phần tử đứng trước nó. */
void removeDupSort(int arr[], int *n, struct Steps *s) {
    for (int i = 0; i < *n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < *n - 1 - i; j++) {
            s->comps++;
            if (arr[j] > arr[j + 1]) {
                int t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
                s->assigns += 3;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
    if (*n == 0) return;
    int w = 1;                                   // arr[0..w-1] là phần đã không trùng
    for (int i = 1; i < *n; i++) {
        s->comps++;
        if (arr[i] != arr[w - 1]) {
            arr[w++] = arr[i];
            s->assigns++;
        }
    }
    *n = w;
}

int main() {
    /* Ví dụ cố định */
    int a[SIZE] = {5, 3, 5, 1, 3, 3, 8}, b[SIZE] = {5, 3, 5, 1, 3, 3, 8};
    int na = 7, nb = 7;
    struct Steps s1 = {0, 0}, s2 = {0, 0};
    removeDupLinear(a, &na, &s1);
    removeDupSort(b, &nb, &s2);
    printf("Phuong an 1: ");
    printArray(a, na);
    printf("Phuong an 2: ");
    printArray(b, nb);

    /* Thống kê: 1000 mảng n = 100, giá trị trong [0, 50] (chắc chắn có trùng) */
    struct Steps t1 = {0, 0}, t2 = {0, 0};
    int runs = 1000, n = 100;
    srand((unsigned)time(NULL));
    for (int r = 0; r < runs; r++) {
        for (int i = 0; i < n; i++) a[i] = b[i] = rand() % 51;
        na = nb = n;
        removeDupLinear(a, &na, &t1);
        removeDupSort(b, &nb, &t2);
    }
    printf("n = %d, %d lan:\n", n, runs);
    printf("Phuong an 1: so sanh TB = %.1f, gan TB = %.1f, tong TB = %.1f\n",
           (double)t1.comps / runs, (double)t1.assigns / runs, (double)(t1.comps + t1.assigns) / runs);
    printf("Phuong an 2: so sanh TB = %.1f, gan TB = %.1f, tong TB = %.1f\n",
           (double)t2.comps / runs, (double)t2.assigns / runs, (double)(t2.comps + t2.assigns) / runs);
    return 0;
}
