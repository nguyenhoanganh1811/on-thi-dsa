#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define SIZE 100
#define CODELEN 11      // 10 ký tự + '\0'

/* Chép chuỗi src sang dst */
void copyString(char dst[], char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

/* Số thứ tự của mã sản phẩm = hai ký tự đầu, ví dụ "07..." -> 7 */
int codeNumber(char code[]) {
    return (code[0] - '0') * 10 + (code[1] - '0');
}

/* Chèn code vào mảng sao cho mảng luôn tăng dần theo số thứ tự
   (giống chèn vào mảng có thứ tự của chương 02). */
void insertCode(char list[][CODELEN], int *n, char code[]) {
    if (*n >= SIZE) return;
    int i = 0;
    while (i < *n && codeNumber(list[i]) < codeNumber(code)) {
        i++;                                   // tìm vị trí chèn
    }
    for (int j = *n; j > i; j--) {
        copyString(list[j], list[j - 1]);      // dời phải từ cuối về
    }
    copyString(list[i], code);
    (*n)++;
}

int main() {
    char list[SIZE][CODELEN];
    char code[CODELEN];
    int n, m;

    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%10s", list[i]);
    }
    scanf("%d", &m);
    for (int j = 0; j < m; j++) {
        scanf("%10s", code);
        insertCode(list, &n, code);
    }

    for (int i = 0; i < n; i++) {
        printf("%s\n", list[i]);
    }
    return 0;
}
