#include <stdio.h>
#include <stdlib.h>

typedef struct NodeType {
    int data;
    struct NodeType* next;
} Node;

typedef struct LinkedListType {
    Node* head;
} LinkedList;

void init(LinkedList* list) {
    list->head = NULL;
}

/* Cấp phát node mới mang data, next = NULL */
Node* makeNode(int data) {
    Node* node = (Node*)malloc(sizeof(Node));
    if (node == NULL) {
        printf("Khong du bo nho!\n");
        exit(1);
    }
    node->data = data;
    node->next = NULL;
    return node;
}

/* Chèn vào đầu: O(1) */
void insertHead(int data, LinkedList* list) {
    Node* node = makeNode(data);
    node->next = list->head;
    list->head = node;
}

/* Chèn vào cuối: duyệt tới TAIL rồi nối, O(n) */
void insertTail(int data, LinkedList* list) {
    Node* node = makeNode(data);
    if (list->head == NULL) { list->head = node; return; }
    Node* tail = list->head;
    while (tail->next != NULL) tail = tail->next;
    tail->next = node;
}

/* Xóa node ĐẦU TIÊN có data == value.
   Trả về 1 nếu xóa được, 0 nếu không tìm thấy. */
int deleteValue(LinkedList* list, int value) {
    Node* prev = NULL;
    Node* cur = list->head;
    while (cur != NULL && cur->data != value) {   // duyệt, nhớ cả node trước
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) return 0;                    // không có value
    if (prev == NULL) list->head = cur->next;     // value nằm ở HEAD
    else prev->next = cur->next;                  // nối node trước với node sau
    free(cur);
    return 1;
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

int main() {
    LinkedList list;
    init(&list);

    // 1. Tạo danh sách 2 12 9 0 11 3 4 8 với HEAD là 2: chèn cuối theo thứ tự
    int values[] = {2, 12, 9, 0, 11, 3, 4, 8};
    for (int i = 0; i < 8; i++)
        insertTail(values[i], &list);
    printf("1.  ");  printList(&list);

    // 2a. Chèn 19 vào đầu
    insertHead(19, &list);
    printf("2a. ");  printList(&list);

    // 2b. Chèn -3 vào cuối
    insertTail(-3, &list);
    printf("2b. ");  printList(&list);

    // 3a. Xóa 19
    deleteValue(&list, 19);
    printf("3a. ");  printList(&list);

    // 3b. Xóa -3
    deleteValue(&list, -3);
    printf("3b. ");  printList(&list);

    freeList(&list);
    return 0;
}
