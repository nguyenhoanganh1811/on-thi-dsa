#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CARDS 20                               // số thẻ trên bàn = sức chứa của hộp

/* Chiếc hộp cao: chỉ bỏ vào / lấy ra ở miệng hộp -> stack */
typedef struct {
    int a[CARDS];
    int top;
} Stack;

void init(Stack *s)          { s->top = -1; }
int  isEmpty(Stack *s)       { return s->top == -1; }
void push(Stack *s, int v)   { s->a[++s->top] = v; }
int  pop(Stack *s)           { return s->a[s->top--]; }

/* Biến ngẫu nhiên: số trên tấm thẻ bốc được, từ 1 đến 10 */
int drawCard(void) {
    return 1 + rand() % 10;
}

/* Hàm đệ quy tạo hộp: bỏ một thẻ vào hộp; nếu đó là thẻ số 1 thì dừng.
   BASE CASE: vừa bỏ thẻ số 1 (hoặc hộp đã đầy 20 thẻ).
   Không cần đếm số thẻ: mỗi lời gọi chỉ lo đúng một thẻ. */
void fillBox(Stack *box) {
    int card = drawCard();
    if (box->top == CARDS - 2) card = 1;       // thẻ cuối cùng chắc chắn là thẻ số 1 (đề cho biết luôn có)
    push(box, card);
    printf("%d ", card);
    if (card == 1)
        return;
    fillBox(box);
}

/* Hàm đệ quy tính tổng: lấy thẻ trên cùng ra, cộng với tổng các thẻ còn lại.
   BASE CASE: hộp rỗng -> tổng bằng 0. */
int sumBox(Stack *box) {
    if (isEmpty(box))
        return 0;
    int card = pop(box);
    return card + sumBox(box);
}

int main() {
    unsigned seed;
    if (scanf("%u", &seed) != 1) seed = (unsigned)time(NULL);   // có thể nhập seed để chạy lại đúng kết quả
    srand(seed);

    Stack box;
    init(&box);
    printf("Bo vao hop: ");
    fillBox(&box);
    printf("\nSo the trong hop: %d\n", box.top + 1);

    /* Kiểm tra lại tổng bằng vòng lặp (không làm thay đổi hộp) */
    int check = 0;
    for (int i = 0; i <= box.top; i++) check += box.a[i];

    int total = sumBox(&box);
    printf("Tong = %d\n", total);
    printf("Kiem tra bang vong lap: %s\n", total == check ? "khop" : "SAI");
    printf("Hop rong: %s\n", isEmpty(&box) ? "co" : "khong");
    return 0;
}
