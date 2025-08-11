#include <stdio.h>

int main(void) {
    int i, N, sum;

    printf("Input any integer : ");
    scanf("%d", &N);

    sum = 0;
    for (i = 1; i <= N; i++)
        sum += i;

    printf("sum of 1 ~ %d is %d\n", N, sum);

    return 0;
}
