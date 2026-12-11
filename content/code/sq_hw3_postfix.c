#include <stdio.h>
#include <string.h>

#define MAXLEN 1001

/* Stack ký tự: chứa phép toán khi chuyển trung tố -> hậu tố */
typedef struct { char a[MAXLEN]; int top; } OpStack;
/* Stack số nguyên: chứa toán hạng khi tính giá trị hậu tố */
typedef struct { int a[MAXLEN]; int top; } NumStack;

/* Độ ưu tiên: * / cao hơn + - */
int priority(char op) {
    return (op == '*' || op == '/') ? 2 : 1;
}

int isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

/* Chuyển biểu thức trung tố (số 1 chữ số, không ngoặc) sang hậu tố.
   Gặp số: ghi ngay ra kết quả.
   Gặp phép toán: lấy khỏi stack mọi phép toán có ưu tiên >= nó (tính từ trái sang), rồi push nó. */
void toPostfix(const char infix[], char postfix[]) {
    OpStack ops;
    ops.top = -1;
    int k = 0;
    for (int i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];
        if (c >= '0' && c <= '9') {
            postfix[k++] = c;
        } else if (isOperator(c)) {
            while (ops.top >= 0 && priority(ops.a[ops.top]) >= priority(c))
                postfix[k++] = ops.a[ops.top--];
            ops.a[++ops.top] = c;
        }                                      // bỏ qua dấu cách và ký tự lạ
    }
    while (ops.top >= 0) postfix[k++] = ops.a[ops.top--];
    postfix[k] = '\0';
}

/* Tính giá trị biểu thức hậu tố bằng stack số.
   Gặp số: push. Gặp phép toán: pop b (trên đỉnh) rồi pop a, push a op b.
   ok = 0 nếu gặp chia cho 0. */
int evalPostfix(const char postfix[], int *ok) {
    NumStack st;
    st.top = -1;
    *ok = 1;
    for (int i = 0; postfix[i] != '\0'; i++) {
        char c = postfix[i];
        if (c >= '0' && c <= '9') {
            st.a[++st.top] = c - '0';
        } else {
            int b = st.a[st.top--];            // toán hạng phải
            int a = st.a[st.top--];            // toán hạng trái
            int r = 0;
            if (c == '+') r = a + b;
            else if (c == '-') r = a - b;
            else if (c == '*') r = a * b;
            else {
                if (b == 0) { *ok = 0; return 0; }
                r = a / b;                     // chia nguyên như C
            }
            st.a[++st.top] = r;
        }
    }
    return st.a[st.top];
}

int main() {
    char infix[MAXLEN], postfix[MAXLEN];
    if (fgets(infix, MAXLEN, stdin) == NULL) return 0;
    infix[strcspn(infix, "\r\n")] = '\0';

    toPostfix(infix, postfix);
    printf("%s\n", postfix);
    int ok;
    int result = evalPostfix(postfix, &ok);
    if (ok) printf("Result = %d\n", result);
    else printf("Loi: chia cho 0\n");
    return 0;
}
