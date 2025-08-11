#include <stdio.h>

int main(void) {
    int i, N, sum;

    printf("Input any integer : ");
    scanf("%d", &N);

    i = 1;
    sum = 0;

    while (i <= N) {
        sum += i;
        i++;
    }

    printf("sum of 1 ~ %d is %d\n", N, sum);

    return 0;
}
