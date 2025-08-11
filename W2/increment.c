#include <stdio.h>

int main(void)
{
    int a = 10, b = 20, c = 30;

    printf("a = %d, b = %d, c = %d\n", a, b, c);
    printf("\ta + b++ 의 결과 = %d\n\n", a + b++);

    printf("a = %d, b = %d, c = %d\n", a, b, c);
    printf("\ta + b++ %% 3 의 결과 = %d\n\n", a + b++ % 3);

    printf("a = %d, b = %d, c = %d\n", a, b, c);
    printf("\t++a / 2 + c++ 의 결과 = %d\n\n", ++a / 2 + c++);

    printf("a = %d, b = %d, c = %d\n", a, b, c);
    printf("\ta++ + ++b + ++c 의 결과 = %d\n\n", a++ + ++b + ++c);
    printf("a = %d, b = %d, c = %d\n", a, b, c);

    return 0;
}
