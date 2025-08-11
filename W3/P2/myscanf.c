#include <stdio.h>   // gets(), getchar() 사용
#include <stdarg.h>  // va_list, va_start, va_arg, va_end 사용
#include "mylib.h"   // str2int() 함수 사용

void myscanf(const char *format, ...) {
    va_list args;
    va_start(args, format);

    const char *ptr = format;
    char buffer[100];  // 입력값을 저장할 버퍼

    while (*ptr) {
        if (*ptr == '%') {
            ptr++;  // '%' 다음 문자 확인
            switch (*ptr) {
                case 'd': {  // 정수 입력
                    int *int_ptr = va_arg(args, int *);  // 정수를 저장할 변수 주소 가져오기
                    gets(buffer);  // 입력받은 문자열을 buffer에 저장
                    *int_ptr = str2int(buffer);  // 문자열을 정수로 변환하여 저장
                    break;
                }
                case 'c': {  // 문자 입력
                    char *char_ptr = va_arg(args, char *);  // 문자를 저장할 변수 주소 가져오기
                    *char_ptr = getchar();  // 한 문자 입력받아 저장
                    getchar();  // 개행 문자 제거
                    break;
                }
                case 's': {  // 문자열 입력
                    char *str_ptr = va_arg(args, char *);  // 문자열을 저장할 변수 주소 가져오기
                    gets(str_ptr);  // 문자열 입력받아 저장
                    break;
                }
                default:
                    break;
            }
        }
        ptr++;
    }

    va_end(args);
}
