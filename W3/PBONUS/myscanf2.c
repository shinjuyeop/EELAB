#include <stdio.h>   // gets(), getchar() 사용
#include <stdarg.h>  // va_list, va_start, va_arg, va_end 사용
#include "mylib.h"   // str2int() 함수 사용

void myscanf2(const char *format, ...) {
    va_list args;
    va_start(args, format);

    const char *ptr = format;
    char buffer[100];  // 입력값을 저장할 버퍼
    char *buf_ptr = buffer;  // 버퍼 포인터

    gets(buffer);  // 한 줄 전체 입력받아 buffer에 저장

    while (*ptr) {
        if (*ptr == '%') {
            ptr++;  // '%' 다음 문자 확인
            switch (*ptr) {
                case 'd': {  // 정수 입력
                    int *int_ptr = va_arg(args, int *);  // 정수 변수 주소 가져오기
                    *int_ptr = str2int(buf_ptr);  // 문자열을 정수로 변환하여 저장
                    while (*buf_ptr && *buf_ptr != ' ') buf_ptr++;
                    if (*buf_ptr == ' ') buf_ptr++;  // 공백 스킵
                    break;
                }
                case 'c': {  // 문자 입력
                    char *char_ptr = va_arg(args, char *);  // 문자 변수 주소 가져오기
                    *char_ptr = *buf_ptr;  // 첫 번째 문자 저장
                    buf_ptr++;  
                    while (*buf_ptr && *buf_ptr == ' ') buf_ptr++;  // 공백 스킵
                    break;
                }
                case 's': {  // 문자열 입력
                    char *str_ptr = va_arg(args, char *);  // 문자열 변수 주소 가져오기
                    while (*buf_ptr && *buf_ptr != ' ') {
                        *str_ptr++ = *buf_ptr++;  // 문자열 복사
                    }
                    *str_ptr = '\0';  // 문자열 종료
                    if (*buf_ptr == ' ') buf_ptr++;  // 공백 스킵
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
