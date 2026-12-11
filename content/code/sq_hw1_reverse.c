#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define MAXLEN 1001                            // tối đa 1000 ký tự + '\0'

/* Stack ký tự dùng cho cách 2 */
typedef struct {
    char a[MAXLEN];
    int top;
} CharStack;

void init(CharStack *s)            { s->top = -1; }
int  isEmpty(CharStack *s)         { return s->top == -1; }
void push(CharStack *s, char c)    { s->a[++s->top] = c; }
char pop(CharStack *s)             { return s->a[s->top--]; }

/* Cách 1: xử lý mảng thông thường — đổi chỗ str[i] và str[n-1-i], chỉ cần đi nửa chuỗi */
void reverseArray(char str[]) {
    int n = (int)strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - 1 - i];
        str[n - 1 - i] = temp;
    }
}

/* Cách 2: dùng stack — push toàn bộ, rồi pop ra theo thứ tự ngược (LIFO) */
void reverseStack(char str[]) {
    CharStack s;
    init(&s);
    for (int i = 0; str[i] != '\0'; i++) push(&s, str[i]);
    int i = 0;
    while (!isEmpty(&s)) str[i++] = pop(&s);
}

int main() {
    char str[MAXLEN], copy[MAXLEN];

    /* fgets đọc cả dòng (kể cả dấu cách) và không bao giờ tràn mảng */
    if (fgets(str, MAXLEN, stdin) == NULL) return 0;
    str[strcspn(str, "\r\n")] = '\0';          // bỏ ký tự xuống dòng ở cuối
    strcpy(copy, str);

    reverseArray(str);
    printf("Cach 1 (mang) : %s\n", str);
    reverseStack(copy);
    printf("Cach 2 (stack): %s\n", copy);
    return 0;
}
