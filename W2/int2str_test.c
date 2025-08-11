#include <stdio.h>
#include "mylib.h"

int main() {
    int num1 = 12345;
    int num2 = -67890;
    char str[20];
    
    int2str(num1, str);
    printf("정수: %6d, 변환된 문자열 : %s\n", num1, str);
    int2str(num2, str);
    printf("정수: %6d, 변환된 문자열 : %s\n", num2, str);

    return 0;
}