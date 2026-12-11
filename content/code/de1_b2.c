#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

/* Một node của danh sách liên kết đơn */
typedef struct NodeType {
    int data;
    struct NodeType* next;
} Node;

/* Danh sách được đại diện bởi con trỏ head */
typedef struct LinkedListType {
    Node* head;
} LinkedList;

/* Cấp phát node mới, kiểm tra NULL */
Node* makeNode(int data) {
    Node* node = (Node*)malloc(sizeof(Node));
    if (node == NULL) { printf("Khong du bo nho!\n"); exit(1); }
    node->data = data;
    node->next = NULL;
    return node;
}

/* F x: thêm vào đầu — O(1) */
void insertHead(LinkedList* list, int data) {
    Node* node = makeNode(data);
    node->next = list->head;
    list->head = node;
}

/* A x: thêm vào cuối — duyệt tới TAIL, O(n) */
void insertTail(LinkedList* list, int data) {
    Node* node = makeNode(data);
    if (list->head == NULL) { list->head = node; return; }   // danh sách rỗng
    Node* cur = list->head;
    while (cur->next != NULL) cur = cur->next;
    cur->next = node;
}

/* D x: xóa node ĐẦU TIÊN có data == x. Trả về 1 nếu xóa được, 0 nếu không có */
int deleteValue(LinkedList* list, int x) {
    Node* prev = NULL;
    Node* cur = list->head;
    while (cur != NULL && cur->data != x) {    // đi tìm, nhớ node đứng trước
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) return 0;
    if (prev == NULL) list->head = cur->next;  // xóa đầu
    else prev->next = cur->next;               // nối node trước với node sau
    free(cur);
    return 1;
}

/* R: đảo ngược danh sách bằng 3 con trỏ prev / cur / next */
void reverse(LinkedList* list) {
    Node* prev = NULL;
    Node* cur = list->head;
    while (cur != NULL) {
        Node* next = cur->next;   // giữ phần còn lại trước khi đổi chiều
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    list->head = prev;
}

/* P: in danh sách và số node */
void printList(LinkedList* list) {
    int count = 0;
    for (Node* cur = list->head; cur != NULL; cur = cur->next) {
        printf("%d -> ", cur->data);
        count++;
    }
    printf("NULL (%d node)\n", count);
}

/* Giải phóng toàn bộ danh sách */
void freeList(LinkedList* list) {
    while (list->head != NULL) {
        Node* temp = list->head;
        list->head = temp->next;
        free(temp);
    }
}

int main() {
    LinkedList list;
    list.head = NULL;
    char cmd;
    int x;
    while (scanf(" %c", &cmd) == 1 && cmd != 'Q') {   // " %c" bỏ qua khoảng trắng, xuống dòng
        if (cmd == 'A' && scanf("%d", &x) == 1) insertTail(&list, x);
        else if (cmd == 'F' && scanf("%d", &x) == 1) insertHead(&list, x);
        else if (cmd == 'D' && scanf("%d", &x) == 1) {
            if (!deleteValue(&list, x)) printf("Khong co %d\n", x);
        }
        else if (cmd == 'R') reverse(&list);
        else if (cmd == 'P') printList(&list);
    }
    freeList(&list);
    return 0;
}
