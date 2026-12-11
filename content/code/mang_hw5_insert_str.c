#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define SIZE 100
#define MAXM 101

/* Chép chuỗi src sang dst từng ký tự (kể cả '\0') */
void copyString(char dst[], char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

/* Chèn chuỗi value vào mảng chuỗi arr tại chỉ số index.
   Mỗi "phần tử" là một hàng của mảng 2 chiều → dời cả hàng. */
void insertString(char arr[][MAXM], int *n, char value[], int index) {
    if (*n >= SIZE || index < 0 || index > *n) return;
    for (int i = *n; i > index; i--) {
        copyString(arr[i], arr[i - 1]);      // dời hàng i-1 sang hàng i
    }
    copyString(arr[index], value);
    (*n)++;
}

/* In các chuỗi trên một dòng, cách nhau bởi dấu cách */
void printStrings(char arr[][MAXM], int n) {
    for (int i = 0; i < n; i++) {
        printf("%s ", arr[i]);
    }
    printf("\n");
}

int main() {
    char arr[SIZE][MAXM];
    char value[MAXM];
    int n, m, index;

    scanf("%d %d", &n, &m);                  // số chuỗi và độ dài mỗi chuỗi
    for (int i = 0; i < n; i++) {
        scanf("%100s", arr[i]);
    }
    scanf("%d", &index);                     // chỉ số cần chèn
    scanf("%100s", value);                   // chuỗi cần chèn

    insertString(arr, &n, value, index);
    printStrings(arr, n);
    return 0;
}
