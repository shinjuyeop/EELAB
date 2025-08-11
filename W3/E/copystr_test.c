#include <stdio.h>
#include "mylib.h"

int main(void) {
    const char msg[] = "hello world";  // 원본 문자열
    char buffer[20];  // 복사될 문자열 버퍼

    copystr(msg, buffer);  // 문자열 복사 실행

    printf("Duplicated string is %s\n", buffer);  // 복사된 문자열 출력
    return 0;
}
