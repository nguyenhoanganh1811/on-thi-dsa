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
        if (s[i + j] != sub[j]) return 0;
        j++;
    }
    return 1;
}

/* Xóa mọi mã độc khỏi s trong MỘT lượt duyệt:
   i đọc từ trái sang, w là chỗ ghi tiếp theo (w <= i).
   Gặp mã độc tại i thì nhảy qua (không chép), ngược lại chép s[i] về s[w]. */
void cleanPacket(char s[], char virus[][MAXLEN], int k) {
    int i = 0, w = 0;
    while (s[i] != '\0') {
        int skip = 0;
        for (int t = 0; t < k && !skip; t++) {
            if (virus[t][0] != '\0' && matchAt(s, i, virus[t])) {
                skip = (int)strlen(virus[t]);     // bỏ qua cả đoạn mã độc
            }
        }
        if (skip > 0) {
            i += skip;
        } else {
            s[w++] = s[i++];                      // giữ lại ký tự sạch
        }
    }
    s[w] = '\0';                                  // chuỗi mới ngắn hơn
}

int main() {
    char packet[MAXLEN], line[MAXLEN];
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

    cleanPacket(packet, virus, k);
    printf("%s\n", packet);
    return 0;
}
