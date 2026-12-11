#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define SIZE 100

/* Tìm value trong mảng arr có n phần tử.
   Trả về chỉ số ĐẦU TIÊN tìm được, hoặc -1 nếu không có. */
int searchArray(int arr[], int n, int value) {
    int index = -1;
    for (int i = 0; i < n; i++) {
        if (arr[i] == value) {
            index = i;
            break;              // chỉ cần chỉ số đầu tiên → dừng ngay
        }
    }
    return index;
}

int main() {
    int n;
    int arr[SIZE];
    int value;

    /* Input arr and value */
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }
    scanf("%d", &value);

    int index = searchArray(arr, n, value);
    if (index == -1)
        printf("Not found!\n");
    else
        printf("Found %d at %d\n", value, index);
    return 0;
}
