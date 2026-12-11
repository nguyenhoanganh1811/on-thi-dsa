#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct NodeType {
    int data;
    struct NodeType* next;
} Node;

typedef struct LinkedListType {
    Node* head;
} LinkedList;

void init(LinkedList* list) { list->head = NULL; }

Node* makeNode(int data) {
    Node* node = (Node*)malloc(sizeof(Node));
    if (node == NULL) { printf("Khong du bo nho!\n"); exit(1); }
    node->data = data;
    node->next = NULL;
    return node;
}

/* 1.1 Chèn data vào vị trí thứ k (đếm từ 1) — dùng vòng lặp.
   k = 1: chèn đầu; k = n + 1: chèn cuối. Trả về 0 nếu k không hợp lệ. */
int insertAt(LinkedList* list, int k, int data) {
    if (k < 1) return 0;
    if (k == 1) {                              // chèn đầu: không có node đứng trước
        Node* node = makeNode(data);
        node->next = list->head;
        list->head = node;
        return 1;
    }
    Node* prev = list->head;                   // tìm node thứ k - 1
    for (int i = 1; i < k - 1 && prev != NULL; i++)
        prev = prev->next;
    if (prev == NULL) return 0;                // k > n + 1
    Node* node = makeNode(data);
    node->next = prev->next;                   // Bước 2: nối node mới với phần sau
    prev->next = node;                         // Bước 3: node trước trỏ tới node mới
    return 1;
}

/* 1.2 Xóa node ở vị trí thứ k (đếm từ 1) — dùng vòng lặp.
   Trả về 0 nếu k không hợp lệ. */
int deleteAt(LinkedList* list, int k) {
    if (k < 1 || list->head == NULL) return 0;
    if (k == 1) {                              // xóa HEAD
        Node* temp = list->head;
        list->head = temp->next;
        free(temp);
        return 1;
    }
    Node* prev = list->head;                   // tìm node thứ k - 1
    for (int i = 1; i < k - 1 && prev != NULL; i++)
        prev = prev->next;
    if (prev == NULL || prev->next == NULL) return 0;   // k > n
    Node* target = prev->next;
    prev->next = target->next;                 // bỏ qua target
    free(target);                              // giải phóng target
    return 1;
}

/* Nhập n phần tử, chèn cuối để giữ đúng thứ tự nhập */
void readList(LinkedList* list) {
    int n, x;
    scanf("%d", &n);
    Node* tail = NULL;
    for (int i = 0; i < n; i++) {
        scanf("%d", &x);
        Node* node = makeNode(x);
        if (tail == NULL) list->head = node; else tail->next = node;
        tail = node;                           // giữ con trỏ tail: chèn cuối O(1)
    }
}

void printList(LinkedList* list) {
    for (Node* node = list->head; node != NULL; node = node->next)
        printf("%d ", node->data);
    printf("\n");
}

void freeList(LinkedList* list) {
    while (list->head != NULL) {
        Node* temp = list->head;
        list->head = temp->next;
        free(temp);
    }
}

/* Input: n, n số, rồi lệnh "i k data" (chèn) hoặc "d k" (xóa) */
int main() {
    LinkedList list;
    init(&list);
    readList(&list);
    char cmd;
    int k, data;
    while (scanf(" %c", &cmd) == 1) {
        if (cmd == 'i' && scanf("%d %d", &k, &data) == 2) {
            if (insertAt(&list, k, data)) printList(&list);
            else printf("Vi tri %d khong hop le\n", k);
        } else if (cmd == 'd' && scanf("%d", &k) == 1) {
            if (deleteAt(&list, k)) printList(&list);
            else printf("Vi tri %d khong hop le\n", k);
        }
    }
    freeList(&list);
    return 0;
}
