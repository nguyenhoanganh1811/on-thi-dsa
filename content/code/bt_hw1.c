#include <stdio.h>
#include <stdlib.h>

#define MAXN 64
#define NIL -1      // đánh dấu "không có nút" trong dãy mã hóa

/* Một nút của cây nhị phân */
typedef struct NodeType {
    int data;
    struct NodeType *left, *right;
} TreeNode;

/* Cấp phát một nút mới mang giá trị data */
TreeNode* makeNode(int data) {
    TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
    if (node == NULL) { printf("Khong du bo nho!\n"); exit(1); }
    node->data = data;
    node->left = node->right = NULL;
    return node;
}

/* Dựng cây từ dãy mã hóa theo từng tầng (level order), NIL = chỗ trống.
   Đọc lần lượt: gốc, rồi con trái / con phải của từng nút theo thứ tự hàng đợi. */
TreeNode* buildLevel(const int code[], int n) {
    if (n == 0 || code[0] == NIL) return NULL;
    TreeNode* queue[MAXN];
    int head = 0, tail = 0, i = 1;
    TreeNode* root = makeNode(code[0]);
    queue[tail++] = root;
    while (head < tail && i < n) {
        TreeNode* cur = queue[head++];
        if (i < n && code[i] != NIL) { cur->left = makeNode(code[i]); queue[tail++] = cur->left; }
        i++;
        if (i < n && code[i] != NIL) { cur->right = makeNode(code[i]); queue[tail++] = cur->right; }
        i++;
    }
    return root;
}

/* Vẽ cây nằm ngang: cây con phải ở trên, cây con trái ở dưới, mỗi tầng thụt 6 khoảng trắng */
void printSideways(TreeNode* node, int depth) {
    if (node == NULL) return;
    printSideways(node->right, depth + 1);
    printf("%*s%d\n", depth * 6, "", node->data);
    printSideways(node->left, depth + 1);
}

/* In các nút theo từng tầng (duyệt theo chiều rộng bằng hàng đợi) */
void printLevels(TreeNode* root) {
    TreeNode* queue[MAXN];
    int head = 0, tail = 0, level = 0;
    if (root == NULL) { printf("  (cay rong)\n"); return; }
    queue[tail++] = root;
    while (head < tail) {
        int count = tail - head;                 // số nút của tầng hiện tại
        printf("  level %d:", level++);
        for (int k = 0; k < count; k++) {
            TreeNode* cur = queue[head++];
            printf(" %d", cur->data);
            if (cur->left)  queue[tail++] = cur->left;
            if (cur->right) queue[tail++] = cur->right;
        }
        printf("\n");
    }
}

/* Giải phóng cây */
void freeTree(TreeNode* node) {
    if (node == NULL) return;
    freeTree(node->left);
    freeTree(node->right);
    free(node);
}

/* 4 cây của Homework 1, mã hóa theo tầng (NIL = không có nút) */
const int T11[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
const int T12[] = {50, 17, 76, 9, 23, 54, NIL, NIL, 14, 19, NIL, NIL, 72, 12, NIL, NIL, NIL, 67};
const int T13[] = {15, 11, 26, 8, 12, 20, 30, 6, 9, NIL, 14, NIL, NIL, NIL, 35};
const int T14[] = {3, 1, 10, 13, 5, 11, 16, NIL, NIL, 6, NIL, NIL, NIL, 15, 2, NIL, NIL, 9, 4};
const int* CODES[] = {T11, T12, T13, T14};
const int LENS[] = {15, 18, 15, 19};

int main() {
    for (int t = 0; t < 4; t++) {
        TreeNode* root = buildLevel(CODES[t], LENS[t]);
        printf("===== Cay 1.%d =====\n", t + 1);
        printSideways(root, 0);       // nghiêng đầu sang trái để đọc: gốc ở cột đầu tiên
        printLevels(root);
        freeTree(root);
    }
    return 0;
}
