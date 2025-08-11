#include <stdio.h>

int main(void){
    int num, divisor, N, count = 0;

    printf("Input number : ");
    scanf("%d",&N);
    printf("\n2부터 %d까지의 소수는 ======== \n", N);

    for (num = 2; num <= N; num++) {
        for (divisor = 2; divisor <= num; divisor++) {
            if (num == divisor){
                printf("%5d", num);
                count++;
                if (count % 5 == 0){
                    printf("\n");
                }
            }
            else if ((num % divisor == 0)) {
                break;
            }
        }
    }
    
    return 0;
}