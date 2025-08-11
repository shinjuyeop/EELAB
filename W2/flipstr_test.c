#include <stdio.h>
#include "mylib.h"

int main(void)
{
    const char msg[] = "hello world";
    printf("message is %s\n", msg);
    flipstr((char *)msg);
    printf("reversed message is %s\n", msg);
    return 0;
}