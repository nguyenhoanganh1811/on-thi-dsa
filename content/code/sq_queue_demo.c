#include <stdio.h>
#include <stdbool.h>

#define MAX 7

/* Queue cài bằng mảng: phần tử đầu ở a[head], phần tử cuối ở a[tail] */
typedef struct {
    int head, tail;
    int a[MAX];
} Queue;

/* Khởi tạo: head = 0, tail = -1 (giống slide) */
void init(Queue *q) {
    q->head = 0;
    q->tail = -1;
}

/* IsEmpty: head đã vượt qua tail */
bool isEmpty(Queue *q) {
    return q->head > q->tail;
}

/* IsFull: tail đã ở ô cuối mảng */
bool isFull(Queue *q) {
    return q->tail == MAX - 1;
}

/* Put (Enqueue): thêm vào cuối */
bool put(Queue *q, int value) {
    if (isFull(q)) return false;
    q->tail++;
    q->a[q->tail] = value;
    return true;
}

/* Get (Dequeue): lấy phần tử đầu, head tiến lên một ô */
int get(Queue *q) {
    int value = q->a[q->head];
    q->head++;
    return value;
}

/* Front: xem phần tử đầu mà không xóa */
int front(Queue *q) {
    return q->a[q->head];
}

/* In queue từ đầu đến cuối */
void displayQueue(Queue *q) {
    printf("Queue: ");
    for (int i = q->head; i <= q->tail; i++) printf("%d ", q->a[i]);
    printf("(head = %d, tail = %d)\n", q->head, q->tail);
}

int main() {
    Queue q;
    init(&q);

    /* Trạng thái giống hình trên slide: -5 2 4, head = 0, tail = 2 */
    put(&q, -5);
    put(&q, 2);
    put(&q, 4);
    displayQueue(&q);

    put(&q, 3);                                // PUT 3 -> tail = 3
    displayQueue(&q);

    printf("get: %d\n", get(&q));              // GET -> -5 (vào trước, ra trước)
    displayQueue(&q);
    printf("front: %d\n", front(&q));
    return 0;
}
