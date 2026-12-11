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

/* Đếm số node: duyệt một lượt, O(n) */
int count(LinkedList* list) {
    int c = 0;
    for (Node* p = list->head; p != NULL; p = p->next) c++;
    return c;
}

/* Đảo ngược danh sách tại chỗ bằng 3 con trỏ prev / cur / next.
   Mỗi bước: lật mũi tên của cur quay về prev, rồi cả ba tiến lên 1 node. O(n), không malloc thêm. */
void reverse(LinkedList* list) {
    Node* prev = NULL;
    Node* cur = list->head;
    while (cur != NULL) {
        Node* next = cur->next;   // nhớ node kế TRƯỚC khi lật, nếu không sẽ mất phần sau
        cur->next = prev;         // lật mũi tên
        prev = cur;
        cur = next;
    }
    list->head = prev;            // node cuối cũ thành HEAD mới
}

void printList(LinkedList* list) {
    for (Node* p = list->head; p != NULL; p = p->next) printf("%d ", p->data);
    printf("\n");
}

int main() {
    LinkedList list = { NULL };
    Node* tail = NULL;
    int n, x;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {                 // đọc và chèn cuối (giữ con trỏ tail)
        scanf("%d", &x);
        Node* node = makeNode(x);
        if (tail == NULL) list.head = node; else tail->next = node;
        tail = node;
    }
    printf("So node: %d\n", count(&list));
    reverse(&list);
    printf("Dao nguoc: ");
    printList(&list);
    while (list.head != NULL) {                   // giải phóng
        Node* t = list.head;
        list.head = t->next;
        free(t);
    }
    return 0;
}
