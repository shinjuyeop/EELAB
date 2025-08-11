#include <stdio.h>
#include "mylib.h"

int main() {
    char buffer[34];
    int x = 135;
    int y = -257;

    ItoA(x, buffer, 10);
    printf(" %d는 10진수 문자열로 %s\n", x, buffer);

    ItoA(y, buffer, 10);
    printf(" %d은 10진수 문자열로 %s\n", y, buffer);

    ItoA(x, buffer, 16);
    printf(" %d는 16진수 문자열로 %s\n", x, buffer);

    ItoA(y, buffer, 16);
    printf(" %d은 16진수 문자열로 %s\n", y, buffer);

    ItoA(x, buffer, 2);
    printf(" %d는 2진수 문자열로 %s\n", x, buffer);

    ItoA(y, buffer, 2);
    printf(" %d은 2진수 문자열로 %s\n", y, buffer);

    return 0;
}
