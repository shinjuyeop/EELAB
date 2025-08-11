#include <stdio.h>

int main(void) {
    int number = 0, valid = 0;

    printf("Enter a number between 1 and 45. -->");
    scanf("%d", &number);

    if (number < 1) {
        printf("Number is below 1.\n");
        valid = 0;
    } else if (number > 45) {
        printf("Number is above 45.\n");
        valid = 0;
    } else {
        valid = 1;
    }

    if (valid == 1) {
        printf("The number %d is valid.\n", number);
    } else {
        printf("The number %d is not valid.\n", number);
    }

    return 0;
}
