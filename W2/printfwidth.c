#include <stdio.h>

int main(void) {
    printf("정수 출력(d, o, x) : \t\t|%s\n", "12345");
    printf("%%5d로 15를 출력 \t\t|%5d\n", 15);
    printf("%%5o로 15를 출력 \t\t|%5o\n", 15);
    printf("%%5x로 15를 출력 \t\t|%5x\n\n", 15);

    printf("부동소수 출력(f) : \t\t|%s\n", "123456789");
    printf("%%10f로 4.234를 출력 \t\t|%10f\n", 4.234);
    printf("%%10.4f로 4.234를 출력 \t\t|%10.4f\n\n", 4.234);

    printf("문자(c), 문자열 출력(s) : \t|%s\n", "123456789012345");
    printf("%%+15c로 'A'를 출력 \t\t|%+15c\n", 'A');
    printf("%%-15c로 'A'를 출력 \t\t|%-15c\n", 'A');
    printf("%%+15s로 \"hello\"를 출력 \t\t|%+15s\n", "hello");
    printf("%%-15s로 \"hello\"를 출력 \t\t|%-15s\n", "hello");

    return 0;
}