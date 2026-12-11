#include <stdio.h>
#include <stdbool.h>

/* Kiểm tra các chữ số của n có tăng dần (không giảm) từ trái sang phải.
   So sánh từng cặp chữ số kề nhau, bắt đầu từ HÀNG ĐƠN VỊ đi sang trái;
   gặp cặp sai thì dừng. *comps đếm số phép so sánh 2 chữ số kề nhau. */
bool isAscending(int n, int *comps) {
    *comps = 0;
    while (n >= 10) {
        int right = n % 10;            // chữ số bên phải
        int left = (n / 10) % 10;      // chữ số ngay bên trái nó
        (*comps)++;
        if (left > right) return false;
        n /= 10;                       // bỏ chữ số cuối, xét cặp tiếp theo
    }
    return true;
}

int main() {
    int comps;
    bool ok;

    ok = isAscending(2354, &comps);
    printf("2354: %s, %d phep so sanh\n", ok ? "tang dan" : "khong", comps);
    ok = isAscending(2323, &comps);
    printf("2323: %s, %d phep so sanh\n", ok ? "tang dan" : "khong", comps);
    ok = isAscending(3345, &comps);
    printf("3345: %s, %d phep so sanh\n", ok ? "tang dan" : "khong", comps);

    long long total = 0;
    int count = 0;
    for (int n = 1000; n <= 9999; n++) {
        isAscending(n, &comps);
        total += comps;
        count++;
    }
    printf("Tong so phep so sanh: %lld\n", total);
    printf("Trung binh (1000..9999): %.4f\n", (double)total / count);
    return 0;
}
