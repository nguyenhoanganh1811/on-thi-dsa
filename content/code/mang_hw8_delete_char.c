#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define MAXLEN 1002

/* Xóa ký tự xuống dòng mà fgets để lại ở cuối chuỗi */
void removeNewline(char s[]) {
    int len = (int)strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
}

/* Xóa ký tự tại chỉ số index: dời các ký tự phía sau (kể cả '\0') lùi 1 ô */
void deleteChar(char s[], int index) {
    int len = (int)strlen(s);
    if (index < 0 || index >= len) return;   // chỉ số không hợp lệ
    for (int i = index; i < len; i++) {      // i = len-1 thì chép '\0' từ s[len]
        s[i] = s[i + 1];
    }
}

int main() {
    char s[MAXLEN];
    int index;

    fgets(s, 1001, stdin);
    removeNewline(s);
    scanf("%d", &index);

    deleteChar(s, index);
    printf("%s\n", s);
    return 0;
}
