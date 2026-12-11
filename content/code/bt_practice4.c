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

/* In theo thứ tự giữa (LNR): với cây BST sẽ ra dãy tăng dần */
void printInorder(TreeNode* node) {
    if (node == NULL) return;
    printInorder(node->left);
    printf("%d ", node->data);
    printInorder(node->right);
}

/* Practice 4: tìm và xóa val khỏi cây BST (không có giá trị trùng).
   Theo khung của slide: curr = nút đang xét, prev = cha của curr. */
void delete(BinaryTree* tree, int val) {
    TreeNode* curr = tree->root;    // current node
    TreeNode* prev = NULL;          // previous node (cha của curr)
    while (1) {
        if (curr == NULL) {                                   // case 1: not found
            printf("  case 1: khong tim thay %d\n", val);
            return;
        }
        if (curr->data == val) {
            // delete the curr node
            if (curr->left == NULL && curr->right == NULL) {  // case 2: no child / leaf
                printf("  case 2: %d la nut la -> cat khoi cha\n", val);
                if (prev == NULL) tree->root = NULL;
                else if (prev->left == curr) prev->left = NULL;
                else prev->right = NULL;
                free(curr);
            } else if (curr->left == NULL || curr->right == NULL) {   // case 3: one child
                TreeNode* child = curr->left ? curr->left : curr->right;
                printf("  case 3: %d co 1 con (%d) -> noi cha voi con\n", val, child->data);
                if (prev == NULL) tree->root = child;
                else if (prev->left == curr) prev->left = child;
                else prev->right = child;
                free(curr);
            } else if (curr->right->left == NULL && curr->right->right == NULL) {
                // case 4: 2 children, con phải là lá -> lấy con phải lên thay
                TreeNode* r = curr->right;
                printf("  case 4: %d co 2 con, con phai %d la la -> chep %d len, xoa la\n", val, r->data, r->data);
                curr->data = r->data;
                curr->right = NULL;
                free(r);
            } else {
                // case 5: curr->right is not a leaf -> tìm nút nhỏ nhất của cây con phải
                TreeNode* sp = curr;            // cha của nút thay thế
                TreeNode* s = curr->right;      // nút thay thế (successor)
                while (s->left != NULL) { sp = s; s = s->left; }
                printf("  case 5: %d co 2 con, con phai khong la la -> thay bang %d (nho nhat ben phai)\n", val, s->data);
                curr->data = s->data;
                if (sp == curr) sp->right = s->right;   // successor chính là curr->right
                else sp->left = s->right;               // successor không có con trái
                free(s);
            }
            return;
        }
        prev = curr;                                          // search the val
        curr = (val < curr->data) ? curr->left : curr->right;
    }
}

int main() {
    int a3[] = {50, 25, 75, 10, 33, 56, 89, 4, 11, 40, 52, 61, 82, 95};
    BinaryTree tree;
    init(&tree);
    for (int i = 0; i < 14; i++) insert(&tree, a3[i]);   // cây 1.1.3

    int vals[] = {35, 61, 33, 89, 75};                    // thứ tự ngược: 3.5 -> 3.1
    for (int i = 0; i < 5; i++) {
        printf("delete(%d)\n", vals[i]);
        delete(&tree, vals[i]);
        printf("  NLR: "); print(tree.root);        printf("\n");
        printf("  LNR: "); printInorder(tree.root); printf("\n");
    }
    freeTree(tree.root);
    return 0;
}
