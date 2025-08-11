#include <stdio.h>
#include "mylib.h"

int main(void){
    const char msg[] = "hello world";
    char *ptr;

    ptr = findchr(msg, 'r');
    printf("%c is %d'th value in msg\n",'r', (ptr-msg+1));
    return 0;
}