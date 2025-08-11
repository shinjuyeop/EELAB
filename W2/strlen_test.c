#include <stdio.h>
#include "mylib.h"

int main(void){
    const char msg[] = "hello world" ;
    printf("12345678901234567890\n");
    printf("%s\n", msg);
    
    printf("message length : %d\n", strlen(msg));
    return 0;
}