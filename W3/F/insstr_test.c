#include <stdio.h>
#include "mylib.h"

int main(void) {
    char msg[] = "hello%world";  // 원본 문자열 (치환 대상 포함)
    char msg2[] = "123";  // '%'을 대체할 문자열
    char buffer[20];  // 결과 저장 버퍼

    insstr(msg, msg2, buffer);  // 문자열 치환 실행

    printf("Combined string is %s\n", buffer);  // 변환된 문자열 출력
    return 0;
}
