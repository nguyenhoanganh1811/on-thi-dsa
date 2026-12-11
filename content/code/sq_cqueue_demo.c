#include <stdio.h>
#include <stdbool.h>

#define MAX 4

/* Queue vòng: chỉ số chạy vòng bằng phép % MAX.
   count = số phần tử đang có, dùng để phân biệt rỗng và đầy. */
typedef struct {
    int head, tail, count;
    int a[MAX];
} CQueue;

/* Khởi tạo queue vòng rỗng */
void init(CQueue *q) {
    q->head = 0;
    q->tail = -1;
    q->count = 0;
}

bool isEmpty(CQueue *q) { return q->count == 0; }
bool isFull(CQueue *q)  { return q->count == MAX; }

/* Put: tail tiến một ô theo vòng tròn */
bool put(CQueue *q, int value) {
    if (isFull(q)) return false;
    q->tail = (q->tail + 1) % MAX;             // MAX - 1 -> 0: quay về đầu mảng
    q->a[q->tail] = value;
    q->count++;
    return true;
}

/* Get: lấy a[head], head tiến một ô theo vòng tròn */
int get(CQueue *q) {
    int value = q->a[q->head];
    q->head = (q->head + 1) % MAX;
    q->count--;
    return value;
}

/* Rear: xem phần tử cuối mà không xóa */
int rear(CQueue *q) {
    return q->a[q->tail];
}

/* In từ head, đi đúng count bước theo vòng tròn */
void displayQueue(CQueue *q) {
    printf("Queue: ");
    for (int k = 0; k < q->count; k++) printf("%d ", q->a[(q->head + k) % MAX]);
    printf("(head = %d, tail = %d, count = %d)\n", q->head, q->tail, q->count);
}

int main() {
    CQueue q;
    init(&q);

    for (int v = 1; v <= 4; v++) put(&q, v);   // đầy 4 ô: 1 2 3 4
    displayQueue(&q);
    printf("put 5: %s\n", put(&q, 5) ? "ok" : "Queue is full");

    printf("get: %d\n", get(&q));              // lấy 1, ô 0 trống
    printf("put 5: %s\n", put(&q, 5) ? "ok" : "Queue is full");
    displayQueue(&q);                          // 5 nằm ở ô 0: tail đã quay vòng
    printf("rear: %d\n", rear(&q));
    return 0;
}
