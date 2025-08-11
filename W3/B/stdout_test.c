#include <stdio.h>

int main() {

    char ch = 'A';
    printf("putchar 함수 테스트:\n");
    putchar(ch);
    putchar('\n');  

    char str[] = "Hello, World!";
    printf("\nputs 함수 테스트:\n");
    puts(str);

    return 0;
}