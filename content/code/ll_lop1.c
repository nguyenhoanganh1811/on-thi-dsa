#include <stdio.h>
#include <stdlib.h>

//Định nghĩa node
typedef struct NodeType {
    int data;
    struct NodeType* next;
} Node;

//Định nghĩa Linked list
typedef struct LinkedListType {
    Node* head;
} LinkedList;

//Khởi tạo linked list
void init(LinkedList* list) {
    list->head = NULL;
}

//Hàm tạo node mới: cấp phát vùng nhớ, gán data, next = NULL
Node* makeNode(int data) {
    Node* node = (Node*)malloc(sizeof(Node));
    if (node == NULL) {                  // malloc thất bại trả về NULL
        printf("Khong du bo nho!\n");
        exit(1);
    }
    node->data = data;
    node->next = NULL;
    return node;
}

//Hàm chèn node mới vào đầu danh sách (3 bước của slide)
void insertHead(int data, LinkedList* list) {
    Node* node = makeNode(data);         // Bước 1
    node->next = list->head;             // Bước 2
    list->head = node;                   // Bước 3
}

//Câu 3: xoá phần tử đầu ra khỏi danh sách liên kết
void deleteHead(LinkedList* list) {
    if (list->head == NULL) return;      // danh sách rỗng
    Node* temp = list->head;
    list->head = list->head->next;       // Bước 1: HEAD là node thứ hai
    free(temp);                          // Bước 2: giải phóng node cũ
}

//Hàm in linked list (giữ nguyên của slide, ép kiểu (void*) cho %p)
void printList(LinkedList* list) {
    Node* node = list->head;
    while (node != NULL) {
        printf("Node address: %p | ", (void*)&(node->data));
        printf("data = %d| ", node->data);
        printf("next node address = %p\n", (void*)node->next);
        node = node->next;
    }
    printf("\n");
}

//In gọn chỉ phần data
void printData(LinkedList* list) {
    for (Node* node = list->head; node != NULL; node = node->next)
        printf("%d ", node->data);
    printf("\n");
}

//Giải phóng cả danh sách trước khi thoát
void freeList(LinkedList* list) {
    while (list->head != NULL) deleteHead(list);
}

//Hàm main
int main() {
    LinkedList list;
    init(&list);
    //Tạo danh sách tự động
    for (int i = 0; i < 10; i++)
        insertHead(i, &list);
    //In danh sách
    printList(&list);

    //Câu 2: thêm 15 vào đầu
    insertHead(15, &list);
    printf("Sau khi them 15 vao dau: ");
    printData(&list);

    //Câu 3: xoá phần tử đầu
    deleteHead(&list);
    printf("Sau khi xoa phan tu dau: ");
    printData(&list);

    freeList(&list);
    return 0;
}
