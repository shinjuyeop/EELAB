#include <stdio.h>

int main(void) {
    int x, y;

    printf("Input number 1: ");
    scanf("%d", &x);
    printf("Input number 2: ");
    scanf("%d", &y);

    printf("%d + %d is %d\n", x, y, x + y);
    printf("%d - %d is %d\n", x, y, x - y);
    printf("%d * %d is %d\n", x, y, x * y);
    printf("%d / %d is %d\n", x, y, x / y);
    printf("%d %% %d is %d\n", x, y, x % y);

    return 0;
}
