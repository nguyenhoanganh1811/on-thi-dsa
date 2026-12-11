#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define SIZE 100

/* Queue chứa thời gian qua cầu của những người đang chờ, theo thứ tự lên cầu */
typedef struct {
    int head, tail;
    int a[SIZE];
} Queue;

void init(Queue *q)            { q->head = 0; q->tail = -1; }
int  isEmpty(Queue *q)         { return q->head > q->tail; }
void put(Queue *q, int value)  { q->a[++q->tail] = value; }
int  get(Queue *q)             { return q->a[q->head++]; }

/* Sắp xếp giảm dần (insertion sort, chương 05): người chậm nhất đi trước */
void sortDesc(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i], j = i - 1;
        while (j >= 0 && arr[j] < key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int main() {
    int K, N, t[SIZE];
    scanf("%d", &K);                           // trọng tải cầu (số người)
    scanf("%d", &N);                           // số người
    for (int i = 0; i < N; i++) scanf("%d", &t[i]);

    /* 1. Xếp hàng: người đi lâu nhất lên cầu trước */
    sortDesc(t, N);
    Queue wait;
    init(&wait);
    for (int i = 0; i < N; i++) put(&wait, t[i]);

    /* 2. Cầu có K "chỗ". freeAt[c] = thời điểm chỗ c trống trở lại.
          Mỗi lần lấy người đầu hàng, cho đi vào chỗ trống sớm nhất. */
    int freeAt[SIZE] = {0};
    int total = 0;
    int order[SIZE], m = 0;
    while (!isEmpty(&wait)) {
        int person = get(&wait);
        int c = 0;
        for (int k = 1; k < K; k++)
            if (freeAt[k] < freeAt[c]) c = k;  // chỗ trống sớm nhất
        freeAt[c] += person;                   // người này qua cầu xong lúc freeAt[c]
        if (freeAt[c] > total) total = freeAt[c];
        order[m++] = person;
    }

    /* 3. In kết quả theo mẫu của slide */
    printf("%d\n", total);
    for (int i = 0; i < m; i++) printf(i ? "->%d" : "%d", order[i]);
    printf("\nTong: %d\n", total);
    return 0;
}
