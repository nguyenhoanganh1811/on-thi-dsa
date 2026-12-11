#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/* 3.2 Queue bằng danh sách liên kết đơn.
   head = đầu hàng (get lấy ra ở đây), tail = cuối hàng (put thêm vào đây).
   Giữ thêm con trỏ tail để put cũng O(1) — không phải duyệt tới cuối. */
typedef struct NodeType {
    int data;
    struct NodeType* next;
} Node;

typedef struct QueueType {
    Node* head;
    Node* tail;
    int size;
} Queue;

void init(Queue* q) { q->head = q->tail = NULL; q->size = 0; }

bool isEmpty(Queue* q) { return q->head == NULL; }

/* put: nối node mới vào sau tail */
bool put(Queue* q, int data) {
    Node* node = (Node*)malloc(sizeof(Node));
    if (node == NULL) return false;
    node->data = data;
    node->next = NULL;
    if (q->tail == NULL) q->head = node;      // queue rỗng: node vừa là head vừa là tail
    else q->tail->next = node;
    q->tail = node;
    q->size++;
    return true;
}

/* get: lấy node ở head */
bool get(Queue* q, int* out) {
    if (isEmpty(q)) return false;
    Node* temp = q->head;
    *out = temp->data;
    q->head = temp->next;
    if (q->head == NULL) q->tail = NULL;      // vừa lấy phần tử cuối cùng: nhớ reset tail!
    free(temp);
    q->size--;
    return true;
}

/* front: xem phần tử đầu hàng */
bool front(Queue* q, int* out) {
    if (isEmpty(q)) return false;
    *out = q->head->data;
    return true;
}

void printQueue(Queue* q) {
    printf("Queue (dau -> cuoi):");
    for (Node* n = q->head; n != NULL; n = n->next) printf(" %d", n->data);
    printf("  [size = %d]\n", q->size);
}

int main() {
    Queue q;
    init(&q);
    int x;
    put(&q, 7); put(&q, -5); put(&q, 4);
    printQueue(&q);
    if (get(&q, &x)) printf("get -> %d\n", x);
    if (front(&q, &x)) printf("front -> %d\n", x);
    put(&q, 9);
    printQueue(&q);
    while (get(&q, &x)) printf("get -> %d\n", x);
    if (!get(&q, &x)) printf("Queue rong, khong get duoc\n");
    put(&q, 1);                               // dùng lại sau khi rỗng: tail phải đúng
    printQueue(&q);
    while (get(&q, &x)) {}
    return 0;
}
