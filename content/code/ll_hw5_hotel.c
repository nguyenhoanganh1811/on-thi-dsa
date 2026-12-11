#include <stdio.h>
#include <stdlib.h>

/* Homework 05 — khách sạn 17 tầng (0..16) x 12 phòng (1..12), mã phòng P[tầng].[phòng].
   Mỗi đoàn khách là một DANH SÁCH LIÊN KẾT ĐƠN: HEAD = trưởng đoàn (luôn ở tầng 0),
   mỗi node biết chữ cái đầu tên khách, phòng của mình và con trỏ tới khách tiếp theo.
   Bản đồ phòng lưu con trỏ tới node đang ở phòng đó, nên "vào một phòng" là biết ngay
   tên khách và phòng của người tiếp theo trong đoàn. */

#define FLOORS 17
#define ROOMS 12
#define MAXG 10

typedef struct GuestType {
    char name;                    // chữ cái đầu tên khách
    int floor, room;              // phòng đang ở
    int group;                    // số thứ tự đoàn (1..MAXG)
    struct GuestType* next;       // khách tiếp theo trong đoàn
} Guest;

typedef struct GroupType {
    Guest* head;                  // trưởng đoàn
    int size;
} Group;

int busy[FLOORS][ROOMS + 1];      // 0 = còn trống, 1 = có người (cột 0 không dùng)
Guest* who[FLOORS][ROOMS + 1];    // khách của đoàn đang ở phòng này (NULL nếu trống / khách lẻ)
Group groups[MAXG + 1];
int groupCount = 0;

/* Bộ sinh số ngẫu nhiên tự viết (LCG) để mọi máy, mọi trình biên dịch ra cùng kết quả */
unsigned long seed = 2026;
int rnd(int n) {
    seed = (seed * 1103515245UL + 12345UL) % 2147483648UL;
    return (int)(seed % (unsigned long)n);
}

/* Trạng thái ban đầu theo hình ví dụ của slide: dòng đầu là tầng 16, dòng cuối là tầng 0 */
const char* START[FLOORS] = {
    "000100010010", "001100100111", "010011010010", "101000101011", "001101000100",
    "111010110011", "100100101100", "001001010011", "010000101101", "001110010010",
    "101001000001", "010010110011", "100100001101", "001010100010", "100101011001",
    "101000101010", "000000000011"
};

void loadHotel(void) {
    for (int i = 0; i < FLOORS; i++) {
        int f = FLOORS - 1 - i;
        for (int r = 1; r <= ROOMS; r++) {
            busy[f][r] = START[i][r - 1] - '0';
            who[f][r] = NULL;
        }
    }
}

/* Đếm số phòng trống trong các tầng [from..to] */
int countEmpty(int from, int to) {
    int c = 0;
    for (int f = from; f <= to; f++)
        for (int r = 1; r <= ROOMS; r++)
            if (!busy[f][r]) c++;
    return c;
}

/* Chọn ngẫu nhiên một phòng trống trong các tầng [from..to]. Trả về 0 nếu hết phòng. */
int pickRoom(int from, int to, int* floor, int* room) {
    int total = countEmpty(from, to);
    if (total == 0) return 0;
    int k = rnd(total);                       // chọn phòng trống thứ k
    for (int f = from; f <= to; f++)
        for (int r = 1; r <= ROOMS; r++)
            if (!busy[f][r] && k-- == 0) { *floor = f; *room = r; return 1; }
    return 0;
}

/* Tạo node khách và cho vào phòng (f, r) */
Guest* makeGuest(char name, int g, int f, int r) {
    Guest* p = (Guest*)malloc(sizeof(Guest));
    if (p == NULL) { printf("Khong du bo nho!\n"); exit(1); }
    p->name = name; p->group = g; p->floor = f; p->room = r; p->next = NULL;
    busy[f][r] = 1;
    who[f][r] = p;
    return p;
}

/* Thêm một khách vào CUỐI đoàn g (khách thường: tầng 1..16 để chừa tầng trệt cho trưởng đoàn) */
Guest* addMember(int g, char name) {
    int f, r;
    if (!pickRoom(1, FLOORS - 1, &f, &r)) { printf("Het phong cho khach %c\n", name); return NULL; }
    Guest* p = makeGuest(name, g, f, r);
    Guest* tail = groups[g].head;
    while (tail->next != NULL) tail = tail->next;   // duyệt tới TAIL
    tail->next = p;                                  // insert at tail
    groups[g].size++;
    return p;
}

/* Vấn đề 1: check-in một đoàn — names[0] là trưởng đoàn */
int checkInGroup(const char* names) {
    int f, r;
    if (!pickRoom(0, 0, &f, &r)) { printf("Tang tret het phong cho truong doan\n"); return 0; }
    int g = ++groupCount;
    groups[g].head = makeGuest(names[0], g, f, r);   // HEAD
    groups[g].size = 1;
    for (int i = 1; names[i] != '\0'; i++) addMember(g, names[i]);
    return g;
}

/* Vấn đề 2: tiếp tân nhập phòng trưởng đoàn -> in cả đoàn */
void showGroup(int f, int r) {
    if (f < 0 || f >= FLOORS || r < 1 || r > ROOMS || who[f][r] == NULL) {
        printf("P%d.%d: khong co khach doan o phong nay\n", f, r);
        return;
    }
    Guest* p = who[f][r];
    if (groups[p->group].head != p) {
        printf("P%d.%d: khong phai phong truong doan\n", f, r);
        return;
    }
    printf("Doan %d (%d khach):", p->group, groups[p->group].size);
    for (; p != NULL; p = p->next)
        printf(" %c[P%d.%d]", p->name, p->floor, p->room);
    printf("\n");
}

/* Khách lẻ trả phòng -> phòng trống */
void singleCheckOut(int f, int r) {
    if (busy[f][r] && who[f][r] == NULL) busy[f][r] = 0;
}

/* Vấn đề 4: khách ở phòng (f, r) rời đoàn — xóa node khỏi danh sách của đoàn */
void leaveGroup(int f, int r) {
    Guest* p = who[f][r];
    if (p == NULL) { printf("P%d.%d: khong co khach doan\n", f, r); return; }
    Group* g = &groups[p->group];
    if (g->head == p) { printf("P%d.%d la truong doan, khong tach rieng duoc\n", f, r); return; }
    Guest* prev = g->head;
    while (prev->next != p) prev = prev->next;   // tìm node đứng trước p
    prev->next = p->next;                         // delete at anywhere
    g->size--;
    busy[f][r] = 0;
    who[f][r] = NULL;
    printf("Khach %c roi doan %d, phong P%d.%d tro lai trong\n", p->name, p->group, f, r);
    free(p);
}

/* Vấn đề 5: cả đoàn check-out THEO THỨ TỰ trong danh sách: luôn xóa HEAD */
void checkOutGroup(int g) {
    printf("Doan %d check-out:", g);
    while (groups[g].head != NULL) {
        Guest* p = groups[g].head;
        groups[g].head = p->next;                 // delete at head
        busy[p->floor][p->room] = 0;
        who[p->floor][p->room] = NULL;
        printf(" P%d.%d", p->floor, p->room);
        free(p);
    }
    groups[g].size = 0;
    printf("\n");
}

/* In bản đồ: . trống, # khách lẻ, số = đoàn (0 là đoàn 10) */
void printHotel(void) {
    for (int f = FLOORS - 1; f >= 0; f--) {
        printf("Tang %2d  ", f);
        for (int r = 1; r <= ROOMS; r++) {
            char c = '.';
            if (who[f][r] != NULL) c = (char)('0' + who[f][r]->group % 10);
            else if (busy[f][r]) c = '#';
            printf("%c", c);
        }
        printf("\n");
    }
    printf("So phong con trong: %d\n", countEmpty(0, FLOORS - 1));
}

int main() {
    loadHotel();
    printf("Ban dau: %d phong trong (tang tret: %d)\n", countEmpty(0, FLOORS - 1), countEmpty(0, 0));

    /* 10 đoàn với số người như ví dụ của slide (12, 10, 9, 13, 15, 14, 12, 15, 10, 10).
       Chữ cái là tên tự đặt; chữ đầu tiên là trưởng đoàn. */
    const char* LIST[MAXG] = {
        "ABCDEFGHIJKL", "MNOPQRSTUV", "BCDFGHKLM", "NPQRSTVXYABCD", "EFGHIKLMNOPQRST",
        "UVXYABCDEFGHIK", "LMNOPQRSTUVX", "YABCDEFGHIKLMNO", "PQRSTUVXYA", "BCDEFGHIKL"
    };

    printf("\n== Van de 1: xep 10 doan ==\n");
    for (int i = 0; i < MAXG; i++) {
        int g = checkInGroup(LIST[i]);
        Guest* h = groups[g].head;
        printf("Doan %d: %d khach, truong doan %c o P%d.%d\n", g, groups[g].size, h->name, h->floor, h->room);
    }
    printHotel();

    printf("\n== Van de 2: tra cuu theo phong truong doan ==\n");
    Guest* lead3 = groups[3].head;
    showGroup(lead3->floor, lead3->room);
    Guest* member = lead3->next;
    showGroup(member->floor, member->room);      // phòng của thành viên, không phải trưởng đoàn

    printf("\n== Van de 3: khach le tra phong, bo sung khach cho doan ==\n");
    singleCheckOut(16, 4);
    singleCheckOut(15, 3);
    singleCheckOut(9, 3);
    printf("Phong trong sau khi khach le tra phong: %d\n", countEmpty(0, FLOORS - 1));
    addMember(3, 'X');
    addMember(3, 'Z');
    addMember(7, 'W');
    showGroup(lead3->floor, lead3->room);

    printf("\n== Van de 4: mot so khach roi doan ==\n");
    Guest* second = lead3->next;                  // khách thứ 2 của đoàn 3
    leaveGroup(second->floor, second->room);
    leaveGroup(lead3->floor, lead3->room);        // thử tách trưởng đoàn
    showGroup(lead3->floor, lead3->room);

    printf("\n== Van de 5: doan 3 check-out ==\n");
    checkOutGroup(3);
    printHotel();

    for (int g = 1; g <= groupCount; g++)         // giải phóng bộ nhớ các đoàn còn lại
        while (groups[g].head != NULL) {
            Guest* p = groups[g].head;
            groups[g].head = p->next;
            free(p);
        }
    return 0;
}
