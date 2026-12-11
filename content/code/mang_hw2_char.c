#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define MAXLEN 1001

/* Đổi chữ hoa thành chữ thường (tự viết, không dùng ctype.h) */
char toLowerChar(char c) {
    if (c >= 'A' && c <= 'Z') return (char)(c - 'A' + 'a');
    return c;
}

/* Xóa ký tự xuống dòng mà fgets để lại ở cuối chuỗi */
void removeNewline(char s[]) {
    int len = (int)strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
}

/* Tìm ký tự c trong chuỗi s, không phân biệt hoa thường.
   Trả về chỉ số đầu tiên, hoặc -1. */
int searchChar(char s[], char c) {
    int len = (int)strlen(s);
    for (int i = 0; i < len; i++) {
        if (toLowerChar(s[i]) == toLowerChar(c)) return i;
    }
    return -1;
}

int main() {
    char s[MAXLEN];
    char c;

    fgets(s, MAXLEN, stdin);                 // dòng 1: chuỗi
    removeNewline(s);
    scanf(" %c", &c);                        // dòng 2: ký tự (dấu cách bỏ qua khoảng trắng)

    int idx = searchChar(s, c);
    if (idx == -1)
        printf("Not found!\n");
    else
        printf("Found %c at %d\n", c, idx);
    return 0;
}
