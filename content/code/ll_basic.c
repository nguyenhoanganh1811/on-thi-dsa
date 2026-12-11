#include <stdio.h>
#include <stdlib.h>

/* Cấu trúc node và danh sách liên kết đơn theo slide DSA09 */
typedef struct NodeType {
    int data;                    // dữ liệu của node
    struct NodeType* next;       // con trỏ tới node tiếp theo
} Node;

typedef struct LinkedListType {
    Node* head;                  // node đầu tiên, NULL nếu danh sách rỗng
} LinkedList;

/* Khởi tạo danh sách rỗng */
void init(LinkedList* list) {
    list->head = NULL;
}

/* Bước 1 của mọi thao tác chèn: cấp phát node mang data, next = NULL */
Node* makeNode(int data) {
    Node* node = (Node*)malloc(sizeof(Node));
    if (node == NULL) {                       // hết bộ nhớ
        printf("Khong du bo nho!\n");
        exit(1);
    }
    node->data = data;
    node->next = NULL;
    return node;
}

/* Insert at Head: O(1) */
void insertHead(int data, LinkedList* list) {
    Node* node = makeNode(data);   // Bước 1
    node->next = list->head;       // Bước 2: next của node mới trỏ tới HEAD
    list->head = node;             // Bước 3: node mới trở thành HEAD
}

/* Insert at Tail: phải duyệt tới TAIL nên O(n) */
void insertTail(int data, LinkedList* list) {
    Node* node = makeNode(data);   // Bước 1
    if (list->head == NULL) {      // danh sách rỗng: node mới vừa là HEAD vừa là TAIL
        list->head = node;
        return;
    }
    Node* tail = list->head;
    while (tail->next != NULL)     // Bước 2: tìm node cuối cùng
        tail = tail->next;
    tail->next = node;             // Bước 2-3: TAIL cũ trỏ tới node mới, node mới là TAIL
}

/* Insert at anywhere: chèn data vào SAU node prev (prev khác NULL) */
void insertAfter(Node* prev, int data) {
    Node* node = makeNode(data);   // Bước 1
    node->next = prev->next;       // Bước 2: node mới trỏ tới node đứng sau prev
    prev->next = node;             // Bước 3: prev trỏ tới node mới
}

/* Delete at head: O(1) */
void deleteHead(LinkedList* list) {
    if (list->head == NULL) return;          // rỗng thì không làm gì
    Node* temp = list->head;                 // giữ lại để còn free
    list->head = list->head->next;           // Bước 1: HEAD là node thứ hai
    free(temp);                              // Bước 2: giải phóng node vừa xóa
}

/* Delete at tail: duyệt tới node trước TAIL, O(n) */
void deleteTail(LinkedList* list) {
    if (list->head == NULL) return;
    if (list->head->next == NULL) {          // chỉ có 1 node
        free(list->head);
        list->head = NULL;
        return;
    }
    Node* prev = list->head;
    while (prev->next->next != NULL)         // Bước 1: dừng ở node trước TAIL
        prev = prev->next;
    free(prev->next);                        // Bước 2: giải phóng TAIL cũ
    prev->next = NULL;                       // node trước TAIL thành TAIL mới
}

/* Delete at anywhere: xóa node đứng SAU prev */
void deleteAfter(Node* prev) {
    Node* target = prev->next;
    if (target == NULL) return;              // prev là TAIL, không có gì để xóa
    prev->next = target->next;               // Bước 1: nối prev với node sau target
    free(target);                            // Bước 2: giải phóng target
}

/* Tìm node đầu tiên có data == value, trả về NULL nếu không có */
Node* search(LinkedList* list, int value) {
    Node* node = list->head;
    while (node != NULL && node->data != value)
        node = node->next;
    return node;
}

/* In danh sách: 8 -> 12 -> 19 -> NULL */
void printList(LinkedList* list) {
    Node* node = list->head;
    while (node != NULL) {
        printf("%d -> ", node->data);
        node = node->next;
    }
    printf("NULL\n");
}

/* Giải phóng toàn bộ danh sách */
void freeList(LinkedList* list) {
    while (list->head != NULL)
        deleteHead(list);
}

int main() {
    LinkedList list;
    init(&list);

    // Danh sách của slide: 8 -> 12 -> 19
    insertTail(8, &list);
    insertTail(12, &list);
    insertTail(19, &list);
    printf("Ban dau:        "); printList(&list);

    insertHead(7, &list);
    printf("insertHead(7):  "); printList(&list);
    deleteHead(&list);

    insertTail(7, &list);
    printf("insertTail(7):  "); printList(&list);
    deleteTail(&list);

    insertAfter(search(&list, 12), 7);       // chèn 7 sau node 12
    printf("chen 7 sau 12:  "); printList(&list);
    deleteAfter(search(&list, 12));          // xóa node sau 12 (chính là 7)

    deleteHead(&list);
    printf("deleteHead:     "); printList(&list);
    insertHead(8, &list);

    deleteTail(&list);
    printf("deleteTail:     "); printList(&list);
    insertTail(19, &list);

    deleteAfter(search(&list, 8));           // xóa node sau 8 (chính là 12)
    printf("xoa 12 (giua):  "); printList(&list);

    printf("search(19): %s\n", search(&list, 19) != NULL ? "co" : "khong");
    printf("search(12): %s\n", search(&list, 12) != NULL ? "co" : "khong");

    freeList(&list);
    printf("Sau freeList:   "); printList(&list);
    return 0;
}
