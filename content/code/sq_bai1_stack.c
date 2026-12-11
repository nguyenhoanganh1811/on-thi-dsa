#include <stdio.h>
#include <stdlib.h>
#define MAX 5

/* Cấu trúc Stack của slide: mảng a có MAX phần tử và chỉ số đỉnh top */
typedef struct Stack_type {
    int a[MAX];
    int top;
} Stack;

/* Khởi tạo stack rỗng */
void init(Stack *s) {
    s->top = -1;
}

/* isEmpty: trả về 1 nếu stack rỗng */
int isEmpty(Stack *s) {
    return s->top == -1;
}

/* isFull: trả về 1 nếu stack đã có MAX phần tử */
int isFull(Stack *s) {
    return s->top == MAX - 1;
}

/* push: thêm value vào đỉnh (main đã kiểm tra isFull trước khi gọi) */
void push(Stack *s, int value) {
    s->top++;
    s->a[s->top] = value;
}

/* pop: lấy value ở đỉnh ra (main đã kiểm tra isEmpty trước khi gọi) */
int pop(Stack *s) {
    int value = s->a[s->top];
    s->top--;
    return value;
}

/* displayStack: in các phần tử từ đáy lên đỉnh */
void displayStack(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack: (rong)\n");
        return;
    }
    printf("Stack:");
    for (int i = 0; i <= s->top; i++) printf(" %d", s->a[i]);
    printf("  <- top = %d\n", s->top);
}

/* main giữ nguyên theo slide, chỉ đổi void main thành int main */
int main() {
    Stack s;
    init(&s);
    int num[6] = {1, -2, 3, -4, 5, -6};
    // push
    printf("MAX = %d\n\n", MAX);
    printf("PUSH\n");
    for (int i = 0; i < 6; i++) {
        printf("push %d: \n", num[i]);
        if (!isFull(&s)) {
            push(&s, num[i]);
            displayStack(&s);
            printf("\n");
        }
        else
            printf("Stack is full. \n\n");
    }
    // pop
    printf("POP\n");
    int i = 0;
    while (!isEmpty(&s)) {
        printf("pop %d: %d\n", i, pop(&s));
        displayStack(&s);
        i++;
        printf("\n");
    }
    return 0;
}
