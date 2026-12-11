#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define MAXLEN 1002
#define MAXK 5

/* Xóa ký tự xuống dòng mà fgets để lại ở cuối chuỗi */
void removeNewline(char s[]) {
    int len = (int)strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
}

/* Kiểm tra chuỗi con sub có xuất hiện trong s bắt đầu tại chỉ số i không */
int matchAt(char s[], int i, char sub[]) {
    int j = 0;
    while (sub[j] != '\0') {
        if (s[i + j] != sub[j]) return 0;   // s hết chuỗi thì s[i+j]='\0' ≠ sub[j]
        j++;
    }
    return 1;
}

/* Tìm MỌI vị trí xuất hiện của sub trong s (linear search từng vị trí).
   Ghi các vị trí vào pos[], trả về số lần xuất hiện. */
int findAll(char s[], char sub[], int pos[]) {
    int n = (int)strlen(s), m = (int)strlen(sub), cnt = 0;
    for (int i = 0; i + m <= n; i++) {
        if (matchAt(s, i, sub)) pos[cnt++] = i;
    }
    return cnt;
}

int main() {
    char packet[MAXLEN], line[MAXLEN];
    char virus[MAXK][MAXLEN];
    int k, pos[MAXLEN];

    fgets(packet, MAXLEN, stdin);            // gói tin
    removeNewline(packet);
    fgets(line, MAXLEN, stdin);              // số lượng mã độc
    sscanf(line, "%d", &k);
    for (int t = 0; t < k; t++) {
        fgets(virus[t], MAXLEN, stdin);      // từng mã độc
        removeNewline(virus[t]);
    }

    for (int t = 0; t < k; t++) {
        int cnt = findAll(packet, virus[t], pos);
        printf("%d %s", cnt, virus[t]);
        for (int i = 0; i < cnt; i++) {
            printf(i == 0 ? " %d" : ", %d", pos[i]);
        }
        printf("\n");
    }
    return 0;
}
