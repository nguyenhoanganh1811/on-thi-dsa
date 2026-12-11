#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

/* Một nút của cây nhị phân */
typedef struct NodeType {
    int data;
    struct NodeType *left, *right;
} TreeNode;

/* Cấp phát nút mới */
TreeNode* makeNode(int data) {
    TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
    if (node == NULL) { printf("Khong du bo nho!\n"); exit(1); }
    node->data = data;
    node->left = node->right = NULL;
    return node;
}

/* Chèn theo luật BST (đệ quy), bỏ qua số trùng; trả về gốc của cây con */
TreeNode* insert(TreeNode* node, int data) {
    if (node == NULL) return makeNode(data);
    if (data < node->data) node->left = insert(node->left, data);
    else if (data > node->data) node->right = insert(node->right, data);
    return node;
}

/* Duyệt LNR và NLR */
void printLNR(TreeNode* node) {
    if (node == NULL) return;
    printLNR(node->left);
    printf("%d ", node->data);
    printLNR(node->right);
}
void printNLR(TreeNode* node) {
    if (node == NULL) return;
    printf("%d ", node->data);
    printNLR(node->left);
    printNLR(node->right);
}

/* Chiều cao = level lớn nhất (cây 1 nút cao 0, cây rỗng -1) */
int height(TreeNode* node) {
    if (node == NULL) return -1;
    int a = height(node->left), b = height(node->right);
    return 1 + (a > b ? a : b);
}

/* Số lá */
int countLeaves(TreeNode* node) {
    if (node == NULL) return 0;
    if (node->left == NULL && node->right == NULL) return 1;
    return countLeaves(node->left) + countLeaves(node->right);
}

/* Level của giá trị k (gốc level 0), -1 nếu không có */
int levelOf(TreeNode* node, int k) {
    int level = 0;
    while (node != NULL) {
        if (k == node->data) return level;
        node = (k < node->data) ? node->left : node->right;
        level++;
    }
    return -1;
}

/* Xóa k theo luật BST; nút 2 con thay bằng nút nhỏ nhất của cây con phải (như DSA10) */
TreeNode* deleteNode(TreeNode* node, int k) {
    if (node == NULL) return NULL;                       // không tìm thấy
    if (k < node->data) node->left = deleteNode(node->left, k);
    else if (k > node->data) node->right = deleteNode(node->right, k);
    else if (node->left == NULL || node->right == NULL) {  // lá hoặc 1 con
        TreeNode* child = node->left ? node->left : node->right;
        free(node);
        return child;
    } else {                                             // 2 con
        TreeNode* s = node->right;
        while (s->left != NULL) s = s->left;
        node->data = s->data;
        node->right = deleteNode(node->right, s->data);
    }
    return node;
}

/* Giải phóng cây theo LRN */
void freeTree(TreeNode* node) {
    if (node == NULL) return;
    freeTree(node->left);
    freeTree(node->right);
    free(node);
}

int main() {
    TreeNode* root = NULL;
    int n, x, k;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &x);
        root = insert(root, x);
    }
    scanf("%d", &k);

    printf("LNR: "); printLNR(root); printf("\n");
    printf("NLR: "); printNLR(root); printf("\n");
    printf("Chieu cao: %d, so la: %d\n", height(root), countLeaves(root));

    int lv = levelOf(root, k);
    if (lv < 0) {
        printf("%d khong co trong cay\n", k);
    } else {
        printf("%d o level %d\n", k, lv);
        root = deleteNode(root, k);
        printf("NLR sau khi xoa %d: ", k); printNLR(root); printf("\n");
    }
    freeTree(root);
    return 0;
}
