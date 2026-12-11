#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define MAX 100

/* Stack cài bằng mảng: top = chỉ số phần tử đỉnh, -1 là rỗng (như DSA06) */
typedef struct {
    char data[MAX];
    int top;
} Stack;

void initStack(Stack *s) { s->top = -1; }
int isEmptyStack(Stack *s) { return s->top == -1; }
int push(Stack *s, char x) {
    if (s->top == MAX - 1) return 0;   // đầy
    s->data[++s->top] = x;
    return 1;
}
char pop(Stack *s) { return s->data[s->top--]; }   // gọi khi chắc chắn không rỗng

/* Queue cài bằng mảng: lấy ra ở head, thêm vào ở tail */
typedef struct {
    char data[MAX];
    int head, tail;
} Queue;

void initQueue(Queue *q) { q->head = 0; q->tail = -1; }
int put(Queue *q, char x) {
    if (q->tail == MAX - 1) return 0;  // đầy
    q->data[++q->tail] = x;
    return 1;
}
char get(Queue *q) { return q->data[q->head++]; }  // gọi khi chắc chắn không rỗng

/* Câu a: đổi số thập phân sang nhị phân.
   Chia 2 liên tục, đẩy số dư vào stack; pop ra theo thứ tự ngược = chữ số từ trái sang phải. */
void toBinary(unsigned int number) {
    Stack s;
    initStack(&s);
    if (number == 0) push(&s, '0');
    while (number > 0) {
        push(&s, (char)('0' + number % 2));
        number /= 2;
    }
    while (!isEmptyStack(&s)) printf("%c", pop(&s));
    printf("\n");
}

/* Câu b: chuỗi đối xứng? Đưa từng ký tự vào cả stack lẫn queue.
   Stack trả ra theo thứ tự ngược, queue trả ra theo thứ tự xuôi: khớp hết thì đối xứng. */
int isPalindrome(const char *str) {
    Stack s;
    Queue q;
    initStack(&s);
    initQueue(&q);
    int len = (int)strlen(str);
    for (int i = 0; i < len; i++) {
        push(&s, str[i]);
        put(&q, str[i]);
    }
    for (int i = 0; i < len; i++)
        if (pop(&s) != get(&q)) return 0;
    return 1;
}

int main() {
    unsigned int number;
    char str[MAX];
    scanf("%u", &number);
    scanf("%99s", str);                  // giới hạn 99 ký tự + '\0'

    printf("Nhi phan cua %u: ", number);
    toBinary(number);
    printf("\"%s\" %s\n", str, isPalindrome(str) ? "la chuoi doi xung" : "khong la chuoi doi xung");
    return 0;
}
