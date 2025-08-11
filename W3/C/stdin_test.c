#include <stdio.h>
#include "mylib.h"

int main() {
    char buffer[100];
    char ch;

    printf("Input integer number: ");
    gets(buffer);
    printf("Received Number is %d\n", str2int(buffer));

    printf("Input your name: ");
    gets(buffer);
    printf("Your name is %s\n", buffer);

    printf("Input your blood type: ");
    ch = getchar();
    printf("Your blood type is %c\n", ch);

    printf("Another char 0x%X is received.\n", getchar());  // 엔터('\n') ASCII 값 출력

    return 0;
}
