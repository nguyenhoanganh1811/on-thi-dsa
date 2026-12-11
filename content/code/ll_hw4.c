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

Node* makeNode(int data) {
    Node* node = (Node*)malloc(sizeof(Node));
    if (node == NULL) { printf("Khong du bo nho!\n"); exit(1); }
    node->data = data;
    node->next = NULL;
    return node;
}

/* Chèn data vào vị trí k của danh sách bắt đầu từ node head — ĐỆ QUY.
   Trả về head mới của danh sách đó. *ok = 0 nếu k không hợp lệ.
   Base case 1: k == 1  -> node mới đứng đầu, trỏ tới head cũ.
   Base case 2: head == NULL mà k > 1 -> vị trí vượt quá n + 1.
   Lời gọi đệ quy: chèn vào vị trí k - 1 của danh sách con bắt đầu từ head->next. */
Node* insertRec(Node* head, int k, int data, int* ok) {
    if (k == 1) {
        Node* node = makeNode(data);
        node->next = head;
        return node;
    }
    if (head == NULL || k < 1) { *ok = 0; return head; }
    head->next = insertRec(head->next, k - 1, data, ok);
    return head;
}

/* Xóa node ở vị trí k — ĐỆ QUY, trả về head mới.
   Base case 1: head == NULL -> k > n, không xóa được.
   Base case 2: k == 1 -> xóa chính head, trả về head->next.
   Lời gọi đệ quy: xóa vị trí k - 1 của danh sách con head->next. */
Node* deleteRec(Node* head, int k, int* ok) {
    if (head == NULL || k < 1) { *ok = 0; return head; }
    if (k == 1) {
        Node* rest = head->next;
        free(head);
        return rest;
    }
    head->next = deleteRec(head->next, k - 1, ok);
    return head;
}

/* Hàm bọc theo đúng kiểu của Homework 01 */
int insertAt(LinkedList* list, int k, int data) {
    int ok = 1;
    list->head = insertRec(list->head, k, data, &ok);
    return ok;
}
int deleteAt(LinkedList* list, int k) {
    int ok = 1;
    list->head = deleteRec(list->head, k, &ok);
    return ok;
}

/* In danh sách cũng viết đệ quy: in node đầu rồi in phần còn lại */
void printRec(Node* head) {
    if (head == NULL) { printf("\n"); return; }
    printf("%d ", head->data);
    printRec(head->next);
}

/* Giải phóng đệ quy: giải phóng phần sau trước rồi tới node hiện tại */
void freeRec(Node* head) {
    if (head == NULL) return;
    freeRec(head->next);
    free(head);
}

/* Input giống Homework 01: n, n số, rồi các lệnh "i k data" / "d k" */
int main() {
    LinkedList list;
    list.head = NULL;
    int n, x;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {            // chèn vào vị trí i: thêm vào cuối
        scanf("%d", &x);
        insertAt(&list, i, x);
    }
    char cmd;
    int k, data;
    while (scanf(" %c", &cmd) == 1) {
        if (cmd == 'i' && scanf("%d %d", &k, &data) == 2) {
            if (insertAt(&list, k, data)) printRec(list.head);
            else printf("Vi tri %d khong hop le\n", k);
        } else if (cmd == 'd' && scanf("%d", &k) == 1) {
            if (deleteAt(&list, k)) printRec(list.head);
            else printf("Vi tri %d khong hop le\n", k);
        }
    }
    freeRec(list.head);
    return 0;
}
