#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/* 3.1 Stack bằng danh sách liên kết đơn: đỉnh stack = HEAD.
   push = chèn đầu, pop = xóa đầu -> cả hai O(1), không bao giờ "đầy" như mảng. */
typedef struct NodeType {
    int data;
    struct NodeType* next;
} Node;

typedef struct StackType {
    Node* top;        // HEAD của danh sách
    int size;         // số phần tử (tiện cho in ấn, không bắt buộc)
} Stack;

void init(Stack* s) { s->top = NULL; s->size = 0; }

bool isEmpty(Stack* s) { return s->top == NULL; }

/* push: tạo node, cho next trỏ vào đỉnh cũ, đỉnh mới là node này */
bool push(Stack* s, int data) {
    Node* node = (Node*)malloc(sizeof(Node));
    if (node == NULL) return false;          // chỉ "đầy" khi hết bộ nhớ
    node->data = data;
    node->next = s->top;
    s->top = node;
    s->size++;
    return true;
}

/* pop: lấy data ở đỉnh, đỉnh lùi xuống node kế, free node cũ */
bool pop(Stack* s, int* out) {
    if (isEmpty(s)) return false;
    Node* temp = s->top;
    *out = temp->data;
    s->top = temp->next;
    free(temp);
    s->size--;
    return true;
}

/* peek: xem đỉnh, không xóa */
bool peek(Stack* s, int* out) {
    if (isEmpty(s)) return false;
    *out = s->top->data;
    return true;
}

/* In từ đỉnh xuống đáy */
void printStack(Stack* s) {
    printf("Stack (dinh -> day):");
    for (Node* n = s->top; n != NULL; n = n->next) printf(" %d", n->data);
    printf("  [size = %d]\n", s->size);
}

void freeStack(Stack* s) {
    int x;
    while (pop(s, &x)) {}
}

int main() {
    Stack s;
    init(&s);
    int x;
    // Chuỗi lệnh giống Bài 1 của DSA06
    push(&s, 3); push(&s, 5); push(&s, -1);
    printStack(&s);
    if (pop(&s, &x)) printf("pop -> %d\n", x);
    if (peek(&s, &x)) printf("peek -> %d\n", x);
    push(&s, 8);
    printStack(&s);
    while (pop(&s, &x)) printf("pop -> %d\n", x);
    if (!pop(&s, &x)) printf("Stack rong, khong pop duoc\n");
    freeStack(&s);
    return 0;
}
