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

/* Practice 3: tìm val trong cây BST, trả về địa chỉ nút hoặc NULL.
   So sánh val với node->data để biết đi trái hay đi phải (như binary search). */
TreeNode* search(TreeNode* node, int val) {
    if (node == NULL) return NULL;              // đi hết nhánh mà không thấy
    if (val == node->data) return node;         // tìm thấy
    if (val < node->data) return search(node->left, val);
    return search(node->right, val);
}

/* In kết quả tìm kiếm: địa chỉ + nội dung nút tìm được */
void report(TreeNode* root, int val) {
    TreeNode* p = search(root, val);
    if (p == NULL) {
        printf("val = %d: khong tim thay -> search tra ve NULL\n", val);
        return;
    }
    printf("val = %d: tim thay tai dia chi %p | data = %d, ", val, (void*)p, p->data);
    if (p->left) printf("con trai = %d, ", p->left->data); else printf("con trai = NULL, ");
    if (p->right) printf("con phai = %d\n", p->right->data); else printf("con phai = NULL\n");
}

int main() {
    int a3[] = {50, 25, 75, 10, 33, 56, 89, 4, 11, 40, 52, 61, 82, 95};
    BinaryTree tree;
    init(&tree);
    for (int i = 0; i < 14; i++) insert(&tree, a3[i]);   // cây 1.1.3

    int vals[] = {75, 89, 33, 61, 35};                    // câu 3.1 -> 3.5
    for (int i = 0; i < 5; i++) {
        printf("3.%d ", i + 1);
        report(tree.root, vals[i]);
    }
    freeTree(tree.root);
    return 0;
}
