#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define MAXLEN 1002     // 1000 ký tự + 1 ký tự chèn thêm + '\0'

/* Xóa ký tự xuống dòng mà fgets để lại ở cuối chuỗi */
void removeNewline(char s[]) {
    int len = (int)strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
}

/* Chèn ký tự c vào chuỗi s tại chỉ số index — giống chèn vào mảng,
   nhưng phải dời cả ký tự kết thúc '\0'. */
void insertChar(char s[], char c, int index) {
    int len = (int)strlen(s);
    if (index < 0 || index > len) return;    // chỉ số không hợp lệ
    for (int i = len + 1; i > index; i--) {  // i = len+1: dời luôn '\0'
        s[i] = s[i - 1];
    }
    s[index] = c;
}

int main() {
    char s[MAXLEN];
    char c;
    int index;

    fgets(s, 1001, stdin);                   // dòng 1: chuỗi (tối đa 1000 ký tự)
    removeNewline(s);
    scanf(" %c %d", &c, &index);             // dòng 2: ký tự và chỉ số

    insertChar(s, c, index);
    printf("%s\n", s);
    return 0;
}
