#include <stdio.h>
#define MAX 7

/* Bài 3: queue vòng. Thêm count để phân biệt "rỗng" và "đầy"
   (cả hai trường hợp đều có thể làm head và tail đứng ở cùng một chỗ). */
typedef struct {
    int head, tail, count;
    int a[MAX];
} Queue;

/* Khởi tạo: head = 0, tail = -1, count = 0 */
void init(Queue *q) {
    q->head = 0;
    q->tail = -1;
    q->count = 0;
}

/* isFull / isEmpty dựa vào count */
int isFull(Queue *q)  { return q->count == MAX; }
int isEmpty(Queue *q) { return q->count == 0; }

/* put: tail tiến một ô theo vòng tròn rồi ghi value */
void put(Queue *q, int value) {
    if (isFull(q)) {
        printf("Put(%d): Queue is full.\n", value);
        return;
    }
    q->tail = (q->tail + 1) % MAX;
    q->a[q->tail] = value;
    q->count++;
}

/* get: lấy a[head], head tiến một ô theo vòng tròn */
int get(Queue *q) {
    int value = q->a[q->head];
    q->head = (q->head + 1) % MAX;
    q->count--;
    return value;
}

/* displayQueue: in đủ count phần tử bắt đầu từ head, cùng vị trí head/tail */
void displayQueue(Queue *q) {
    printf("  Queue:");
    if (isEmpty(q)) printf(" (rong)");
    for (int k = 0; k < q->count; k++) printf(" %d", q->a[(q->head + k) % MAX]);
    printf("  | head = %d, tail = %d\n", q->head, q->tail);
}

/* Thực hiện k lệnh Get liên tiếp, in giá trị lấy ra */
void getMany(Queue *q, int k) {
    for (int i = 0; i < k; i++) {
        if (isEmpty(q)) {
            printf("Get: Queue is empty.\n");
            return;
        }
        printf("Get -> %d\n", get(q));
        displayQueue(q);
    }
}

/* Thực hiện Put lần lượt n giá trị trong mảng vals */
void putMany(Queue *q, int vals[], int n) {
    for (int i = 0; i < n; i++) {
        printf("Put(%d)\n", vals[i]);
        put(q, vals[i]);
        displayQueue(q);
    }
}

int main() {
    Queue q;
    init(&q);
    printf("MAX = %d\n", MAX);
    displayQueue(&q);                          // Queue is empty at the beginning

    int first[7] = {-5, 2, 4, -3, 1, 0, 9};
    putMany(&q, first, 7);                     // Put(-5) Put(2) ... Put(9)
    getMany(&q, 5);                            // Get Get Get Get Get

    int second[3] = {8, 4, -3};
    putMany(&q, second, 3);                    // Put(8) Put(4) Put(-3): tail quay vòng về 0
    getMany(&q, 3);                            // Get Get Get
    return 0;
}
