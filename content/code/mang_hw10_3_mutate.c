#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define MAXLEN 1002
#define MAXOUT 2004     // mỗi ký tự mã độc có thể thành 2 ký tự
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
        if (s[i + j] != sub[j]) return 0;
        j++;
    }
    return 1;
}

/* Làm biến dạng mã độc: sau MỖI ký tự c của mã độc chèn thêm c + 1
   (ký tự liền kề trong bảng ASCII). Kết quả ghi vào out.
   Duyệt s một lượt; phần vừa chèn nằm ở out nên không bị tìm lại. */
void mutatePacket(char s[], char virus[][MAXLEN], int k, char out[]) {
    int i = 0, w = 0;
    while (s[i] != '\0') {
        int hit = -1;
        for (int t = 0; t < k && hit < 0; t++) {
            if (virus[t][0] != '\0' && matchAt(s, i, virus[t])) hit = t;
        }
        if (hit >= 0) {
            for (int j = 0; virus[hit][j] != '\0'; j++) {
                out[w++] = virus[hit][j];               // ký tự gốc
                out[w++] = (char)(virus[hit][j] + 1);   // ký tự chèn thêm
            }
            i += (int)strlen(virus[hit]);
        } else {
            out[w++] = s[i++];
        }
    }
    out[w] = '\0';
}

int main() {
    char packet[MAXLEN], line[MAXLEN], out[MAXOUT];
    char virus[MAXK][MAXLEN];
    int k;

    fgets(packet, MAXLEN, stdin);
    removeNewline(packet);
    fgets(line, MAXLEN, stdin);
    sscanf(line, "%d", &k);
    for (int t = 0; t < k; t++) {
        fgets(virus[t], MAXLEN, stdin);
        removeNewline(virus[t]);
    }

    mutatePacket(packet, virus, k, out);
    printf("%s\n", out);
    return 0;
}
