#include <stdio.h>

#define MAX 20

/* Stack và queue mảng như chương 06 */
typedef struct { int a[MAX]; int top; } Stack;
typedef struct { int a[MAX]; int head, tail; } Queue;

void initStack(Stack *s)          { s->top = -1; }
int  isEmptyStack(Stack *s)       { return s->top == -1; }
void push(Stack *s, int v)        { s->a[++s->top] = v; }
int  pop(Stack *s)                { return s->a[s->top--]; }

void initQueue(Queue *q)          { q->head = 0; q->tail = -1; }
int  isEmptyQueue(Queue *q)       { return q->head > q->tail; }
void put(Queue *q, int v)         { q->a[++q->tail] = v; }
int  get(Queue *q)                { return q->a[q->head++]; }

/* 03a. Pop lần lượt các phần tử cho đến khi stack rỗng — đệ quy thay cho vòng while.
   BASE CASE: stack rỗng. Trước đó: pop một phần tử rồi xử lý phần còn lại. */
void popAll(Stack *s) {
    if (isEmptyStack(s))
        return;
    printf("%d ", pop(s));
    popAll(s);
}

/* 03b. Áp dụng tương tự với queue */
void getAll(Queue *q) {
    if (isEmptyQueue(q))
        return;
    printf("%d ", get(q));
    getAll(q);
}

int main() {
    Stack s;
    Queue q;
    initStack(&s);
    initQueue(&q);
    for (int i = 1; i <= MAX; i++) {           // stack và queue đầy 20 phần tử: 1, 2, ..., 20
        push(&s, i);
        put(&q, i);
    }
    printf("Stack pop: ");
    popAll(&s);
    printf("\nQueue get: ");
    getAll(&q);
    printf("\nCon lai: stack %s, queue %s\n", isEmptyStack(&s) ? "rong" : "chua rong", isEmptyQueue(&q) ? "rong" : "chua rong");
    return 0;
}
