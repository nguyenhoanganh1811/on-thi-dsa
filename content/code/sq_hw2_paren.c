#include <stdio.h>
#include <string.h>

#define MAXLEN 1001

/* Stack lưu VỊ TRÍ của các dấu ngoặc mở, để biết ngoặc đóng đang khớp với ngoặc mở nào */
typedef struct {
    int a[MAXLEN];
    int top;
} Stack;

void init(Stack *s)           { s->top = -1; }
int  isEmpty(Stack *s)        { return s->top == -1; }
void push(Stack *s, int v)    { s->a[++s->top] = v; }
int  pop(Stack *s)            { return s->a[s->top--]; }

/* Trả về dấu ngoặc đóng tương ứng với dấu ngoặc mở c */
char closeOf(char c) {
    if (c == '(') return ')';
    if (c == '[') return ']';
    return '}';
}

int isOpen(char c)  { return c == '(' || c == '[' || c == '{'; }
int isClose(char c) { return c == ')' || c == ']' || c == '}'; }

/* Kiểm tra và sửa biểu thức. Lưu vị trí lỗi (đánh số từ 0) vào errors[], trả về số lỗi.
   Đề cho biết ngoặc luôn đủ cặp và đúng vị trí, chỉ có thể sai LOẠI ngoặc,
   nên ta sửa ngoặc đóng cho khớp với ngoặc mở đang ở đỉnh stack. */
int checkAndFix(char expr[], int errors[]) {
    Stack s;
    init(&s);
    int count = 0;
    for (int i = 0; expr[i] != '\0'; i++) {
        if (isOpen(expr[i])) {
            push(&s, i);
        } else if (isClose(expr[i])) {
            if (isEmpty(&s)) {                 // phòng trường hợp đề cho sai giả thiết
                errors[count++] = i;
                continue;
            }
            int openPos = pop(&s);
            char expected = closeOf(expr[openPos]);
            if (expr[i] != expected) {
                errors[count++] = i;
                expr[i] = expected;            // đề xuất phép tính hợp lệ
            }
        }
    }
    return count;
}

int main() {
    char expr[MAXLEN];
    int errors[MAXLEN];
    if (fgets(expr, MAXLEN, stdin) == NULL) return 0;
    expr[strcspn(expr, "\r\n")] = '\0';

    int count = checkAndFix(expr, errors);
    if (count == 0) {
        printf("No error.\n");
    } else {
        printf("Error at ");
        for (int k = 0; k < count; k++) printf(k ? ", %d" : "%d", errors[k]);
        printf("\n%s\n", expr);
    }
    return 0;
}
