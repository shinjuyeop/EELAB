#include <stdio.h>

int main(void){
    char cmd;

    printf("Input Command :");
    scanf("%c", &cmd);
    
    switch(cmd){
        case 'F' :
            printf("forward porcessing routine");
            break;

        case 'B' :
            printf("backward porcessing routine");
            break;

        case 'L' :
            printf("left processing routine");
            break;

        case 'R' :
            printf("right porcessing routine");
            break;

        case 'S' :
            printf("stop porcessing routine");
            break;

        default :
            printf("Wrong Command !!!");
            break;
    }
    return 0;
}