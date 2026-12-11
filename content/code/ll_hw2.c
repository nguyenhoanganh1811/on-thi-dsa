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

/* a. Chèn data sao cho danh sách luôn GIẢM DẦN.
   Tìm node cuối cùng còn >= data (prev), chèn ngay sau nó. */
void insert(LinkedList* list, int data) {
    Node* node = makeNode(data);
    if (list->head == NULL || list->head->data < data) {   // lớn hơn HEAD: chèn đầu
        node->next = list->head;
        list->head = node;
        return;
    }
    Node* prev = list->head;
    while (prev->next != NULL && prev->next->data >= data) // node sau còn >= data thì đi tiếp
        prev = prev->next;
    node->next = prev->next;
    prev->next = node;
}

/* b. Xóa node có data == value trong danh sách TĂNG DẦN.
   Vì tăng dần nên gặp node > value là dừng sớm, không cần duyệt hết.
   (Tên "delete" của slide là từ khóa trong C++, nên một số IDE báo lỗi khi biên dịch
    file .cpp — lưu file đuôi .c là được.) */
void delete(LinkedList* list, int value) {
    Node* prev = NULL;
    Node* cur = list->head;
    while (cur != NULL && cur->data < value) {    // bỏ qua các số nhỏ hơn value
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL || cur->data != value) {      // gặp số > value hoặc hết danh sách
        printf("Khong co %d\n", value);
        return;
    }
    if (prev == NULL) list->head = cur->next;
    else prev->next = cur->next;
    free(cur);
}

/* Chèn cuối — chỉ dùng để dựng danh sách tăng dần cho câu b */
void insertTail(LinkedList* list, int data) {
    Node* node = makeNode(data);
    if (list->head == NULL) { list->head = node; return; }
    Node* tail = list->head;
    while (tail->next != NULL) tail = tail->next;
    tail->next = node;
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

/* Input:
   dòng 1: n rồi n số -> chèn lần lượt bằng insert (câu a), in sau mỗi lần chèn
   dòng 2: m rồi m số TĂNG DẦN -> danh sách câu b
   dòng 3: q rồi q giá trị cần xóa */
int main() {
    LinkedList desc = { NULL }, asc = { NULL };
    int n, x;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &x);
        insert(&desc, x);
        printf("insert %d: ", x); printList(&desc);
    }
    scanf("%d", &n);
    for (int i = 0; i < n; i++) { scanf("%d", &x); insertTail(&asc, x); }
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &x);
        delete(&asc, x);
        printf("delete %d: ", x); printList(&asc);
    }
    freeList(&desc);
    freeList(&asc);
    return 0;
}
