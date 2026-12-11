#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define SIZE 100
#define MAXK 101

/* So sánh hai chuỗi từng ký tự. Trả về 1 nếu giống hệt nhau. */
int equalString(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && a[i] == b[i]) {
        i++;
    }
    return a[i] == b[i];       // cả hai cùng kết thúc tại i → bằng nhau
}

/* Linear search trên mảng chuỗi: trả về chỉ số đầu tiên, hoặc -1 */
int search(char serialKey[][MAXK], int n, char key[]) {
    for (int i = 0; i < n; i++) {
        if (equalString(serialKey[i], key)) return i;
    }
    return -1;
}

int main() {
    char serialKey[SIZE][MAXK];
    char key[MAXK];
    int n, k;

    scanf("%d", &n);                         // số phần tử
    scanf("%d", &k);                         // độ dài mỗi chuỗi
    for (int i = 0; i < n; i++) {
        scanf("%100s", serialKey[i]);        // chuỗi không chứa dấu cách
    }
    scanf("%100s", key);                     // chuỗi cần tìm

    int idx = search(serialKey, n, key);
    if (idx == -1)
        printf("Not found!\n");
    else
        printf("Found %s at %d\n", key, idx);
    return 0;
}
