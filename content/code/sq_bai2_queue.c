#include <stdio.h>
#define MAX 5

/* Cấu trúc Queue của slide: hai chỉ số head, tail và mảng a có MAX phần tử */
typedef struct {
    int head, tail;
    int a[MAX];
} Queue;

/* Khởi tạo queue rỗng: head = 0, tail = -1 */
void init(Queue *q) {
    q->head = 0;
    q->tail = -1;
}

/* isFull: tail đã ở ô cuối của mảng */
int isFull(Queue *q) {
    return q->tail == MAX - 1;
}

/* isEmpty: head vượt qua tail nghĩa là không còn phần tử */
int isEmpty(Queue *q) {
    return q->head > q->tail;
}

/* put: thêm value vào cuối queue */
void put(Queue *q, int value) {
    q->tail++;
    q->a[q->tail] = value;
}

/* get: lấy phần tử ở đầu queue, head tiến lên một ô */
int get(Queue *q) {
    int value = q->a[q->head];
    q->head++;
    return value;
}

/* displayQueue: in từ head đến tail */
void displayQueue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue: (rong)  head = %d, tail = %d\n", q->head, q->tail);
        return;
    }
    printf("Queue:");
    for (int i = q->head; i <= q->tail; i++) printf(" %d", q->a[i]);
    printf("  head = %d, tail = %d\n", q->head, q->tail);
}

/* main giữ nguyên theo slide */
int main() {
    Queue q;
    init(&q);
    int num[6] = {1, -2, 3, -4, 5, -6};
    // push
    printf("MAX = %d\n\n", MAX);
    printf("PUT\n");
    for (int i = 0; i < 6; i++) {
        printf("put %d: \n", num[i]);
        if (!isFull(&q)) {
            put(&q, num[i]);
            displayQueue(&q);
            printf("\n");
        }
        else
            printf("Queue is full. \n\n");
    }
    // get
    printf("GET\n");
    int i = 0;
    while (!isEmpty(&q)) {
        printf("get %d: %d\n", i, get(&q));
        displayQueue(&q);
        i++;
        printf("\n");
    }
    return 0;
}
