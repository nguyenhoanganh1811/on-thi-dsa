#include <stdio.h>
#include <stdbool.h>

#define MAX 7

/* Stack cài bằng mảng: a[0] là đáy, a[top] là đỉnh; top = -1 nghĩa là rỗng */
typedef struct {
    int a[MAX];
    int top;
} Stack;

/* Khởi tạo stack rỗng */
void init(Stack *s) {
    s->top = -1;
}

/* IsEmpty: không có phần tử nào */
bool isEmpty(Stack *s) {
    return s->top == -1;
}

/* IsFull: đỉnh đã ở ô cuối cùng của mảng */
bool isFull(Stack *s) {
    return s->top == MAX - 1;
}

/* Push: tăng top rồi ghi giá trị vào đỉnh mới. Trả về false nếu đầy */
bool push(Stack *s, int value) {
    if (isFull(s)) return false;
    s->top++;
    s->a[s->top] = value;
    return true;
}

/* Pop: lấy giá trị ở đỉnh rồi giảm top. Gọi khi chắc chắn stack không rỗng */
int pop(Stack *s) {
    int value = s->a[s->top];
    s->top--;
    return value;
}

/* Peek (Top): xem đỉnh mà không xóa */
int peek(Stack *s) {
    return s->a[s->top];
}

/* In stack từ đáy lên đỉnh */
void displayStack(Stack *s) {
    printf("Stack: ");
    for (int i = 0; i <= s->top; i++) printf("%d ", s->a[i]);
    printf("(top = %d)\n", s->top);
}

int main() {
    Stack s;
    init(&s);

    /* Trạng thái giống hình trên slide: -5 2 4, top = 2 */
    push(&s, -5);
    push(&s, 2);
    push(&s, 4);
    displayStack(&s);

    push(&s, 3);                               // PUSH 3 -> top = 3
    displayStack(&s);

    printf("pop: %d\n", pop(&s));              // lấy 3 ra
    printf("pop: %d\n", pop(&s));              // lấy 4 ra (như hình POP trên slide)
    displayStack(&s);
    printf("peek: %d\n", peek(&s));            // đỉnh là 2, không bị xóa
    printf("isEmpty: %s\n", isEmpty(&s) ? "true" : "false");
    return 0;
}
