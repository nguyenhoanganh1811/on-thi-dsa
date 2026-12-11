#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

#define MAXLEN 1001

/* Sinh chuỗi n chữ cái ngẫu nhiên, gồm cả chữ hoa và chữ thường */
void randomLetters(char s[], int n) {
    for (int i = 0; i < n; i++) {
        int k = rand() % 52;                       // 0..25: chữ hoa, 26..51: chữ thường
        s[i] = (char)(k < 26 ? 'A' + k : 'a' + (k - 26));
    }
    s[n] = '\0';
}

/* Bubble sort trên chuỗi: so sánh theo mã ASCII ('A'..'Z' đứng trước 'a'..'z') */
void bubbleSortString(char s[]) {
    int n = (int)strlen(s);
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            if (s[j] > s[j + 1]) {
                char temp = s[j];
                s[j] = s[j + 1];
                s[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

/* Kiểm tra chuỗi đã tăng dần theo ASCII */
bool isSorted(char s[]) {
    for (int i = 1; s[i] != '\0'; i++) {
        if (s[i - 1] > s[i]) return false;
    }
    return true;
}

int main() {
    char s[MAXLEN];

    /* Ví dụ cố định để thấy thứ tự ASCII */
    char demo[] = "DataStructure";
    bubbleSortString(demo);
    printf("DataStructure -> %s\n", demo);

    /* Chuỗi ngẫu nhiên, độ dài nhập từ bàn phím */
    int n;
    scanf("%d", &n);
    srand((unsigned)time(NULL));
    randomLetters(s, n);
    printf("Ngau nhien: %s\n", s);
    bubbleSortString(s);
    printf("Sap xep:    %s\n", s);
    printf("Tang dan: %s\n", isSorted(s) ? "co" : "khong");
    return 0;
}
