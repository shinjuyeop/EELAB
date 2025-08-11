#include <stdio.h>

// 정수를 문자열로 변환하는 함수
void int2str(int num, char *str) {
    int i = 0, sign;

    // 음수 처리
    if ((sign = num) < 0) num = -num;

    // 숫자를 거꾸로 문자열에 저장
    do {
        str[i++] = num % 10 + '0';  // 숫자를 문자로 변환하여 저장
    } while ((num /= 10) > 0);

    // 음수일 경우 '-' 추가
    if (sign < 0) str[i++] = '-';

    str[i] = '\0';  // 문자열 끝 처리

    // 문자열 순서 뒤집기S
    for (int j = 0, k = i - 1; j < k; j++, k--) {
        char temp = str[j];
        str[j] = str[k];
        str[k] = temp;
    }
}

int main(void) {
    int number;
    char str[12];  // 정수를 문자열로 변환할 공간 (최대 11자리 + 널 문자)

    // 사용자로부터 정수 입력 받기
    printf("정수를 입력하세요: ");
    scanf("%d", &number);

    // int2str 함수 호출하여 변환
    int2str(number, str);

    // 변환된 문자열 출력
    printf("변환된 문자열: %s\n", str);

    return 0;
}
