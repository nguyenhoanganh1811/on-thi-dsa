#include <stdio.h>
#include <stdlib.h>

/* Một nút của cây nhị phân */
typedef struct NodeType {
    int data;
    struct NodeType *left, *right;
} TreeNode;

/* Cấp phát một nút mới */
TreeNode* makeNode(int data) {
    TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
    if (node == NULL) { printf("Khong du bo nho!\n"); exit(1); }
    node->data = data;
    node->left = node->right = NULL;
    return node;
}

/* Chèn theo luật BST, viết đệ quy: trả về gốc (có thể mới) của cây con */
TreeNode* insertRec(TreeNode* node, int data) {
    if (node == NULL) return makeNode(data);          // chỗ trống: gắn nút mới
    if (data < node->data) node->left = insertRec(node->left, data);
    else if (data > node->data) node->right = insertRec(node->right, data);
    return node;                                      // trùng: giữ nguyên
}

/* Số nút = 1 (gốc) + số nút cây con trái + số nút cây con phải */
int countNodes(TreeNode* node) {
    if (node == NULL) return 0;
    return 1 + countNodes(node->left) + countNodes(node->right);
}

/* Số lá: nút không có con nào */
int countLeaves(TreeNode* node) {
    if (node == NULL) return 0;
    if (node->left == NULL && node->right == NULL) return 1;
    return countLeaves(node->left) + countLeaves(node->right);
}

/* Chiều cao = level lớn nhất. Quy ước: cây 1 nút cao 0, cây rỗng cao -1 */
int height(TreeNode* node) {
    if (node == NULL) return -1;
    int a = height(node->left), b = height(node->right);
    return 1 + (a > b ? a : b);
}

/* Giá trị nhỏ nhất của BST: đi trái tới cùng */
int minValue(TreeNode* node) {
    while (node->left != NULL) node = node->left;
    return node->data;
}

/* Giải phóng cây */
void freeTree(TreeNode* node) {
    if (node == NULL) return;
    freeTree(node->left);
    freeTree(node->right);
    free(node);
}

int main() {
    int a[] = {8, 10, 3, 6, 14, 1, 7, 13, 4};      // dãy 1.1.2 của Practice 1
    TreeNode* root = NULL;
    for (int i = 0; i < 9; i++) root = insertRec(root, a[i]);

    printf("So nut   : %d\n", countNodes(root));
    printf("So la    : %d\n", countLeaves(root));
    printf("Chieu cao: %d\n", height(root));
    printf("Nho nhat : %d\n", minValue(root));
    freeTree(root);
    return 0;
}
