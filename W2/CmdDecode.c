#include <stdio.h>

int main(void){
    char cmd;

    printf("Input Command :");
    scanf("%c", &cmd);

    if (cmd == 'F') {
        printf("Forward processing routine.\n");
    }
    else if (cmd == 'B') {
        printf("Backward processing routine.\n");
    }
    else if (cmd == 'L') {
        printf("Left processing routine.\n");
    }
    else if (cmd == 'R') {
        printf("Right processing routine.\n");
    }
    else if (cmd == 'S') {
        printf("Stop processing routine.\n");
    }
    else {
        printf("Wrong Command !!!");
    }

    return 0;
}