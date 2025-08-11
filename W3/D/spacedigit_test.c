#include <stdio.h>
#include "mylib.h"

int main() {
    char msg[] = "    1234    hello   ";
    char *ptr = msg;
    int num;
    char str[10];

    // 숫자 앞의 모든 공백 건너뛰기
    while (is_space(*ptr)) 
        ptr++;
    
    printf("current string is : \"%s\"\n", ptr);

    // 정수 추출
    num = 0;
    while (is_digit(*ptr)) {
        num = num * 10 + (*ptr - '0');  // 정수 변환
        ptr++;
    }

    printf("num is %d, remained string is : \"%s\"\n", num, ptr);

    // 숫자 뒤의 공백 건너뛰기
    while (is_space(*ptr)) 
        ptr++;

    // 문자열 복사 (공백이 아닐 때만)
    int i = 0;
    while ((!is_space(*ptr)) && (*ptr != '\0')) {
        str[i++] = *ptr++;
    }
    str[i] = '\0';  // 문자열 종료

    printf("Finally num is %d, str is : %s\n", num, str);

    return 0;
}
