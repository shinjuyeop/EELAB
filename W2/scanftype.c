#include <stdio.h>

int main(void) {
    int height = 0;
    int octnum = 0, hexnum = 0;
    float weight = 0;
    char blood = 0;

    printf("키는 ? ");
    scanf("%d", &height);
    printf("8진수 입력 ? ");
    scanf("%o", &octnum);
    printf("16진수 입력 ? ");
    scanf("%x", &hexnum);
    printf("몸무게(소수로)는 ? ");
    scanf("%f", &weight);
    printf("혈액형은 ? ");

    scanf("\n%c", &blood);

    printf("키는 %d, 숫자1은 %o, 숫자2는 %x 이고,", height, octnum, hexnum);
    printf("\n 몸무게는 %f, 혈액형은 %c 입니다.\n", weight, blood);

    return 0;
}
