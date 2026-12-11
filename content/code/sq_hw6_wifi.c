#include <stdio.h>
#include <stdbool.h>

#define MAX_FLOOR   10                         // số tầng tối đa
#define MAX_AP      4                          // số điểm truy cập tối đa trên một tầng
#define AP_CAP      2                          // mỗi điểm truy cập phục vụ tối đa 2 thiết bị (để demo)
#define WAIT_CAP    20                         // sức chứa hàng chờ của một tầng
#define MAX_DEV     50

/* Queue vòng dùng chung: hàng chờ kết nối của mỗi tầng */
typedef struct {
    int head, tail, count;
    int a[WAIT_CAP];
} Queue;

void qInit(Queue *q)     { q->head = 0; q->tail = -1; q->count = 0; }
bool qPut(Queue *q, int v) {
    if (q->count == WAIT_CAP) return false;
    q->tail = (q->tail + 1) % WAIT_CAP;
    q->a[q->tail] = v;
    q->count++;
    return true;
}
int qGet(Queue *q) {
    int v = q->a[q->head];
    q->head = (q->head + 1) % WAIT_CAP;
    q->count--;
    return v;
}

/* Một điểm truy cập: danh sách thiết bị đang kết nối */
typedef struct {
    int dev[AP_CAP];
    int used;
} AccessPoint;

/* Một tầng: m_i điểm truy cập + một hàng chờ FIFO khi mọi điểm đều đầy */
typedef struct {
    AccessPoint ap[MAX_AP];
    int m;
    Queue waiting;
} Floor;

/* Toàn tòa nhà */
typedef struct {
    Floor floor[MAX_FLOOR];
    int N;
    bool allowed[MAX_DEV];                     // danh sách thiết bị được phép (whitelist)
    int  floorOf[MAX_DEV];                     // tầng thiết bị đang đứng, -1 = ngoài tòa nhà
} Building;

/* Khởi tạo tòa nhà N tầng, tầng i có m[i] điểm truy cập */
void initBuilding(Building *b, int N, int m[]) {
    b->N = N;
    for (int i = 0; i < N; i++) {
        b->floor[i].m = m[i];
        for (int k = 0; k < m[i]; k++) b->floor[i].ap[k].used = 0;
        qInit(&b->floor[i].waiting);
    }
    for (int d = 0; d < MAX_DEV; d++) { b->allowed[d] = false; b->floorOf[d] = -1; }
}

/* Cho thiết bị vào điểm truy cập còn trống, ít tải nhất của tầng f. Trả về chỉ số AP hoặc -1 */
int attach(Floor *fl, int dev) {
    int best = -1;
    for (int k = 0; k < fl->m; k++)
        if (fl->ap[k].used < AP_CAP && (best == -1 || fl->ap[k].used < fl->ap[best].used)) best = k;
    if (best != -1) fl->ap[best].dev[fl->ap[best].used++] = dev;
    return best;
}

/* Gỡ thiết bị khỏi tầng f. Nếu chỗ vừa trống, người đầu hàng chờ được kết nối (FIFO) */
void detach(Floor *fl, int f, int dev) {
    for (int k = 0; k < fl->m; k++) {
        AccessPoint *ap = &fl->ap[k];
        for (int j = 0; j < ap->used; j++) {
            if (ap->dev[j] != dev) continue;
            ap->dev[j] = ap->dev[--ap->used];  // lấy phần tử cuối lấp vào chỗ trống
            if (fl->waiting.count > 0) {
                int next = qGet(&fl->waiting);
                printf("  -> thiet bi %d (dang cho) duoc ket noi AP %d tang %d\n", next, attach(fl, next), f);
            }
            return;
        }
    }
    /* Không có trong AP nào: có thể đang đứng trong hàng chờ -> xóa khỏi hàng chờ */
    Queue *q = &fl->waiting;
    int n = q->count;
    for (int k = 0; k < n; k++) {
        int v = qGet(q);
        if (v != dev) qPut(q, v);              // xoay vòng một lượt, bỏ đúng thiết bị cần gỡ
    }
}

/* Thiết bị dev đi tới tầng f (f = -1: ra khỏi tòa nhà) */
void moveTo(Building *b, int dev, int f) {
    if (!b->allowed[dev]) {                    // chặn truy cập không đúng chức năng
        printf("Thiet bi %d: CHAN (khong co trong danh sach cho phep)\n", dev);
        return;
    }
    int old = b->floorOf[dev];
    if (old == f) return;
    if (old != -1) detach(&b->floor[old], old, dev);
    b->floorOf[dev] = f;
    if (f == -1) { printf("Thiet bi %d roi toa nha\n", dev); return; }
    int k = attach(&b->floor[f], dev);
    if (k != -1) printf("Thiet bi %d: ket noi AP %d tang %d\n", dev, k, f);
    else if (qPut(&b->floor[f].waiting, dev)) printf("Thiet bi %d: tang %d day, xep hang cho\n", dev, f);
    else printf("Thiet bi %d: hang cho tang %d cung day\n", dev, f);
}

int main() {
    Building b;
    int m[2] = {1, 2};                         // tòa nhà 2 tầng: tầng 0 có 1 AP, tầng 1 có 2 AP (M = 3)
    initBuilding(&b, 2, m);
    for (int d = 1; d <= 4; d++) b.allowed[d] = true;

    moveTo(&b, 1, 0);
    moveTo(&b, 2, 0);
    moveTo(&b, 3, 0);                          // tầng 0 chỉ có 1 AP x 2 chỗ -> phải chờ
    moveTo(&b, 9, 0);                          // thiết bị lạ bị chặn
    moveTo(&b, 1, 1);                          // thiết bị 1 lên tầng 1 -> thiết bị 3 được vào
    moveTo(&b, 4, 1);
    moveTo(&b, 2, -1);
    return 0;
}
