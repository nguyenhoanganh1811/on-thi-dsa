#include <stdio.h>
#include <stdlib.h>

/* Một nút của cây: dữ liệu + 2 con trỏ tới con trái và con phải */
typedef struct NodeType {
    int data;
    struct NodeType *left, *right;
} TreeNode;

/* Cây nhị phân được đại diện bởi con trỏ root (nút gốc) */
typedef struct BinaryTreeType {
    struct NodeType *root;
} BinaryTree;

/* Cấp phát một nút mới mang giá trị data, chưa có con */
TreeNode* makeNode(int data) {
    TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
    if (node == NULL) {                 // hết bộ nhớ
        printf("Khong du bo nho!\n");
        exit(1);
    }
    node->data = data;
    node->left = node->right = NULL;
    return node;
}

/* In cây theo thứ tự trước (NLR): gốc -> cây con trái -> cây con phải */
void print(TreeNode* node) {
    if (node == NULL) return;           // điểm dừng đệ quy: cây rỗng
    printf("%d ", node->data);
    print(node->left);
    print(node->right);
}

/* In theo thứ tự giữa (LNR): với cây BST sẽ ra dãy tăng dần */
void printInorder(TreeNode* node) {
    if (node == NULL) return;
    printInorder(node->left);
    printf("%d ", node->data);
    printInorder(node->right);
}

/* In theo thứ tự sau (LRN): con trước, gốc sau */
void printPostorder(TreeNode* node) {
    if (node == NULL) return;
    printPostorder(node->left);
    printPostorder(node->right);
    printf("%d ", node->data);
}

/* Khởi tạo cây rỗng: chưa có nút nào */
void init(BinaryTree* tree) {
    tree->root = NULL;
}

/* Chèn data vào cây theo luật BST:
   nhỏ hơn thì đi sang trái, lớn hơn thì đi sang phải, gặp chỗ trống thì gắn nút mới */
void insert(BinaryTree* tree, int data) {
    TreeNode* node = makeNode(data);
    if (tree->root == NULL) {           // cây rỗng: nút mới là gốc
        tree->root = node;
        return;
    }
    TreeNode* curr = tree->root;
    while (1) {
        if (data < curr->data) {
            if (curr->left == NULL) { curr->left = node; return; }
            curr = curr->left;
        } else if (data > curr->data) {
            if (curr->right == NULL) { curr->right = node; return; }
            curr = curr->right;
        } else {                        // trùng giá trị: không chèn
            free(node);
            return;
        }
    }
}

/* Giải phóng toàn bộ cây (con trước, cha sau) */
void freeTree(TreeNode* node) {
    if (node == NULL) return;
    freeTree(node->left);
    freeTree(node->right);
    free(node);
}

int main() {
    /* Ba dãy của Practice 1.1, chèn theo đúng thứ tự nhập */
    int a1[] = {4, 6, 2, 3, 5, 1, 7};
    int a2[] = {8, 10, 3, 6, 14, 1, 7, 13, 4};
    int a3[] = {50, 25, 75, 10, 33, 56, 89, 4, 11, 40, 52, 61, 82, 95};
    int* arrs[] = {a1, a2, a3};
    int lens[] = {7, 9, 14};

    for (int t = 0; t < 3; t++) {
        BinaryTree tree;
        init(&tree);
        for (int i = 0; i < lens[t]; i++) insert(&tree, arrs[t][i]);

        printf("Cay 1.1.%d\n", t + 1);
        printf("  NLR (print): ");  print(tree.root);          printf("\n");
        printf("  LNR        : ");  printInorder(tree.root);   printf("\n");
        printf("  LRN        : ");  printPostorder(tree.root); printf("\n");
        freeTree(tree.root);
    }
    return 0;
}
