#include <stdio.h>
#include <stdbool.h>

#define MAX 100                                // số người tối đa trong hàng đợi

/* Hàng đợi đăng ký: queue vòng chứa mã người dùng (số nguyên duy nhất) */
typedef struct {
    int head, tail, count;
    int id[MAX];
} Queue;

/* Khởi tạo hàng đợi rỗng */
void init(Queue *q) {
    q->head = 0;
    q->tail = -1;
    q->count = 0;
}

/* Vị trí thật trong mảng của người thứ k (k = 0 là người đầu hàng) */
int at(Queue *q, int k) {
    return (q->head + k) % MAX;
}

/* Tìm người dùng userId, trả về thứ tự k trong hàng, hoặc -1 nếu không có */
int findUser(Queue *q, int userId) {
    for (int k = 0; k < q->count; k++)
        if (q->id[at(q, k)] == userId) return k;
    return -1;
}

/* put(): đăng ký người dùng mới vào cuối hàng. Từ chối nếu đầy hoặc đã đăng ký */
bool put(Queue *q, int userId) {
    if (q->count == MAX || findUser(q, userId) != -1) return false;
    q->tail = (q->tail + 1) % MAX;
    q->id[q->tail] = userId;
    q->count++;
    return true;
}

/* get(): lấy người đăng ký sớm nhất (đầu hàng) và xóa khỏi hàng.
   Trả về false nếu hàng rỗng; mã người dùng ghi vào *userId */
bool get(Queue *q, int *userId) {
    if (q->count == 0) return false;
    *userId = q->id[q->head];
    q->head = (q->head + 1) % MAX;
    q->count--;
    return true;
}

/* cancelRegistration(): hủy đăng ký của userId ở BẤT KỲ vị trí nào.
   Dời những người đứng sau lên một chỗ để giữ nguyên thứ tự đăng ký, rồi lùi tail. */
bool cancelRegistration(Queue *q, int userId) {
    int k = findUser(q, userId);
    if (k == -1) return false;
    for (int j = k; j < q->count - 1; j++)
        q->id[at(q, j)] = q->id[at(q, j + 1)];
    q->tail = (q->tail - 1 + MAX) % MAX;       // + MAX để không ra số âm khi tail = 0
    q->count--;
    return true;
}

/* displayQueue(): in toàn bộ người đã đăng ký theo thứ tự */
void displayQueue(Queue *q) {
    printf("Hang doi (%d nguoi):", q->count);
    for (int k = 0; k < q->count; k++) printf(" %d", q->id[at(q, k)]);
    printf("\n");
}

int main() {
    Queue q;
    init(&q);
    int user;

    /* Kịch bản tự soạn để kiểm tra mọi chức năng */
    int regs[5] = {101, 102, 103, 104, 102};
    for (int i = 0; i < 5; i++)
        printf("Dang ky %d: %s\n", regs[i], put(&q, regs[i]) ? "ok" : "bi tu choi (da dang ky)");
    displayQueue(&q);

    printf("Huy %d: %s\n", 102, cancelRegistration(&q, 102) ? "ok" : "khong tim thay");
    printf("Huy %d: %s\n", 999, cancelRegistration(&q, 999) ? "ok" : "khong tim thay");
    displayQueue(&q);

    if (get(&q, &user)) printf("Moi vao su kien: %d\n", user);
    printf("Dang ky 105: %s\n", put(&q, 105) ? "ok" : "bi tu choi");
    displayQueue(&q);

    while (get(&q, &user)) printf("Moi vao su kien: %d\n", user);
    displayQueue(&q);
    return 0;
}
