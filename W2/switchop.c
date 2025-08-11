#include <stdio.h>

int main(void) {
    int invalid_operator = 0;
    char operator;
    int num1, num2, result;

    printf("두 수를 다음과 같은 형태로 입력하세요.\n");
    printf("연산자는 네 가지(+, -, *, /) 중의 하나여야 합니다.\n");
    printf("num1 연산자 num2\n");
    
    scanf("%d %c %d", &num1, &operator, &num2);

    switch (operator) {
        case '*':
            result = num1 * num2;
            break;
        case '/':
            result = num1 / num2;
            break;
        case '+':
            result = num1 + num2;
            break;
        case '-':
            result = num1 - num2;
            break;
        default:
            invalid_operator = 1;
    }

    switch (invalid_operator) {
        case 1:
            printf("연산자가 잘못 입력되었습니다.\n");
            break;
        default:
            printf("\n>>>>>>> 결과는 \n");
            printf("%d %c %d = %d\n", num1, operator, num2, result);
            break;
    }

    return 0;
}
