#include <stdio.h>

int main(void) {
    int value, r_digit;

    printf("반대로 출력할 정수 입력 :");
    scanf("%d", &value);
    printf("\n입력한 수를 반대로 출력하면 >>> ");

    while (value != 0) {
        r_digit = value % 10;  // 마지막 자리 숫자 추출
        printf("%d", r_digit); // 숫자 출력
        value /= 10;           // 마지막 자리 제거
    }

    printf("\n");
    
    return 0;
}