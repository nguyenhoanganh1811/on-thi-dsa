#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define SIZE 100
#define TXT 32

/* Một mỏ đá quý: tọa độ (x, y).
   Giữ thêm chuỗi gốc người dùng nhập để in lại đúng y như vậy
   (ví dụ "8237.20" — nếu in bằng %g sẽ thành 8237.2). */
struct Point {
    double x, y;
    char sx[TXT], sy[TXT];
};

/* Đọc một cặp số thực dưới dạng chuỗi rồi đổi sang double */
void readPoint(struct Point *p) {
    scanf("%31s %31s", p->sx, p->sy);
    p->x = atof(p->sx);
    p->y = atof(p->sy);
}

/* Xóa phần tử tại chỉ số index: dời các phần tử phía sau lùi 1 ô */
void deleteAt(struct Point a[], int *n, int index) {
    for (int i = index; i < *n - 1; i++) {
        a[i] = a[i + 1];                     // struct gán được trực tiếp
    }
    (*n)--;
}

int main() {
    struct Point a[SIZE], target;
    int n;
    int found[SIZE], cnt = 0;                // chỉ số (theo mảng gốc) của các cặp bị xóa

    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        readPoint(&a[i]);
    }
    readPoint(&target);

    /* SEARCH: ghi lại mọi chỉ số trùng tọa độ cần xóa */
    for (int i = 0; i < n; i++) {
        if (a[i].x == target.x && a[i].y == target.y) {
            found[cnt++] = i;
        }
    }
    /* DELETE: xóa từ chỉ số lớn về nhỏ để chỉ số chưa xóa không bị lệch */
    for (int k = cnt - 1; k >= 0; k--) {
        deleteAt(a, &n, found[k]);
    }

    for (int i = 0; i < n; i++) {
        printf("%s %s\n", a[i].sx, a[i].sy);
    }
    if (cnt == 0) {
        printf("Can not delete %s %s from the array!\n", target.sx, target.sy);
    } else {
        printf("Delete %s %s at ", target.sx, target.sy);
        for (int k = 0; k < cnt; k++) {
            printf(k ? ", %d" : "%d", found[k]);
        }
        printf("\n");
    }
    return 0;
}
