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

/* Kiểm tra cây có phải BST không: duyệt LNR, dãy phải tăng dần nghiêm ngặt */
int checkBST(TreeNode* node, int* last, int* first) {
    if (node == NULL) return 1;
    if (!checkBST(node->left, last, first)) return 0;
    if (!*first && node->data <= *last) return 0;
    *first = 0;
    *last = node->data;
    return checkBST(node->right, last, first);
}
int isBST(TreeNode* root) {
    int last = 0, first = 1;
    return checkBST(root, &last, &first);
}

/* 2.1 Tìm val trên cây bất kỳ: thử gốc, rồi tìm ở cây con trái, rồi cây con phải.
   level = tầng của node đang xét; *foundLevel nhận tầng của nút tìm được. */
TreeNode* findAny(TreeNode* node, int val, int level, int* foundLevel) {
    if (node == NULL) return NULL;
    if (node->data == val) { *foundLevel = level; return node; }
    TreeNode* p = findAny(node->left, val, level + 1, foundLevel);
    if (p != NULL) return p;
    return findAny(node->right, val, level + 1, foundLevel);
}

/* 2.2 (BST) Xóa val theo luật BST, trả về gốc mới của cây con.
   2 con: chép giá trị nhỏ nhất của cây con phải lên rồi xóa nút đó. */
TreeNode* deleteBST(TreeNode* node, int val, int* done) {
    if (node == NULL) return NULL;
    if (val < node->data) node->left = deleteBST(node->left, val, done);
    else if (val > node->data) node->right = deleteBST(node->right, val, done);
    else {
        *done = 1;
        if (node->left == NULL || node->right == NULL) {      // 0 hoặc 1 con
            TreeNode* child = node->left ? node->left : node->right;
            free(node);
            return child;
        }
        TreeNode* s = node->right;                            // 2 con
        while (s->left) s = s->left;
        node->data = s->data;
        node->right = deleteBST(node->right, s->data, done);
    }
    return node;
}

/* 2.2 (cây thường) Xóa val: lấy nút sâu nhất, bên phải nhất (nút cuối theo tầng)
   chép đè lên nút cần xóa, rồi cắt nút cuối đó đi. Cây giữ được hình dạng "đầy" nhất có thể. */
int deleteAny(TreeNode** root, int val) {
    TreeNode* queue[MAXN];
    TreeNode* parent[MAXN];
    int head = 0, tail = 0;
    TreeNode* target = NULL;
    if (*root == NULL) return 0;
    queue[tail] = *root; parent[tail++] = NULL;
    while (head < tail) {                    // duyệt hết theo tầng, nhớ cha của từng nút
        TreeNode* cur = queue[head++];
        if (cur->data == val && target == NULL) target = cur;
        if (cur->left)  { parent[tail] = cur; queue[tail++] = cur->left; }
        if (cur->right) { parent[tail] = cur; queue[tail++] = cur->right; }
    }
    if (target == NULL) return 0;
    TreeNode* last = queue[tail - 1];        // nút cuối cùng theo tầng
    TreeNode* lp = parent[tail - 1];
    target->data = last->data;
    if (lp == NULL) *root = NULL;            // cây chỉ có 1 nút
    else if (lp->right == last) lp->right = NULL;
    else lp->left = NULL;
    free(last);
    return 1;
}

/* 2.3 (BST) Chèn val theo luật BST; trả về 0 nếu val đã có */
int insertBST(TreeNode** root, int val) {
    TreeNode** link = root;
    while (*link != NULL) {
        if (val == (*link)->data) return 0;
        link = (val < (*link)->data) ? &(*link)->left : &(*link)->right;
    }
    *link = makeNode(val);
    return 1;
}

/* 2.3 (cây thường) Chèn val vào chỗ trống đầu tiên theo tầng (ưu tiên con trái) */
void insertAny(TreeNode** root, int val) {
    TreeNode* queue[MAXN];
    int head = 0, tail = 0;
    if (*root == NULL) { *root = makeNode(val); return; }
    queue[tail++] = *root;
    while (head < tail) {
        TreeNode* cur = queue[head++];
        if (cur->left == NULL)  { cur->left = makeNode(val);  return; }
        if (cur->right == NULL) { cur->right = makeNode(val); return; }
        queue[tail++] = cur->left;
        queue[tail++] = cur->right;
    }
}

/* 2.4 In các nút ở tầng k (đệ quy: tầng k của cây = tầng k-1 của hai cây con) */
int printLevelK(TreeNode* node, int k) {
    if (node == NULL) return 0;
    if (k == 0) { printf(" %d", node->data); return 1; }
    return printLevelK(node->left, k - 1) + printLevelK(node->right, k - 1);
}

int main() {
    for (int t = 0; t < 4; t++) {
        TreeNode* root = buildLevel(CODES[t], LENS[t]);
        int bst = isBST(root), lv = 0, done = 0;
        printf("===== Cay 1.%d (%s) =====\n", t + 1, bst ? "la BST" : "khong phai BST");

        TreeNode* p = findAny(root, 25, 0, &lv);                       // 2.1
        if (p) printf("2.1 Tim 25: co, o level %d\n", lv);
        else   printf("2.1 Tim 25: khong co trong cay\n");

        if (bst) root = deleteBST(root, 12, &done);                    // 2.2
        else     done = deleteAny(&root, 12);
        printf("2.2 Xoa 12: %s\n", done ? "da xoa" : "khong co 12 de xoa");

        if (bst) {                                                     // 2.3
            if (insertBST(&root, 23)) printf("2.3 Chen 23: da chen theo luat BST\n");
            else printf("2.3 Chen 23: 23 da co trong cay, khong chen trung\n");
        } else {
            insertAny(&root, 23);
            printf("2.3 Chen 23: da chen vao cho trong dau tien theo tang\n");
        }

        printf("2.4 Level 3:");                                        // 2.4
        if (printLevelK(root, 3) == 0) printf(" (khong co nut nao)");
        printf("\n    Cay sau 2.2 va 2.3:\n");
        printLevels(root);
        freeTree(root);
    }
    return 0;
}
