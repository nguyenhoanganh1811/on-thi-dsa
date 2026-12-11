#include <stdio.h>

/* Hàm factorial của slide: tính number! bằng đệ quy */
int factorial(int number) {
    if (number == 1)                           // BASE CASE: dừng đệ quy
        return 1;
    return factorial(number - 1) * number;     // gọi lại chính nó với đối số nhỏ hơn
}

/* Bản có in vết: depth = độ sâu lời gọi, dùng để thụt lề cho dễ nhìn */
int factorialTrace(int number, int depth) {
    for (int i = 0; i < depth; i++) printf("  ");
    if (number == 1) {
        printf("factorial(1) = 1   <- BASE CASE\n");
        return 1;
    }
    printf("To get factorial(%d), need factorial(%d)\n", number, number - 1);
    int result = factorialTrace(number - 1, depth + 1) * number;
    for (int i = 0; i < depth; i++) printf("  ");
    printf("factorial(%d) = %d\n", number, result);
    return result;
}

int main() {
    printf("Calculate factorial(7).\n");
    int r = factorialTrace(7, 0);
    printf("Result: factorial(7) = %d\n", r);
    printf("Kiem tra ham cua slide: factorial(10) = %d\n", factorial(10));
    return 0;
}
