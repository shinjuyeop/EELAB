#include <stdio.h>

int main() {
    // 문자열 초기화
    char str[] = "Hello, world!";

    // 포인터를 문자열의 첫 번째 문자로 설정
    char *ptr = str;

    // 포인터를 사용하여 문자열 출력
    printf("Using pointer to print the string: ");
    while (*ptr != '\0') {
        printf("%c", *ptr);
        ptr++;
    }
    printf("\n");

    // 포인터를 사용하여 문자열 길이 계산
    ptr = str;  // 포인터를 다시 문자열 처음으로 설정
    int length = 0;
    while (*ptr != '\0') {
        length++;
        ptr++;
    }

    printf("Length of the string using pointer: %d\n", length);

    return 0;
}
