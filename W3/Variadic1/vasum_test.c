#include <stdio.h>
#include <stdarg.h>

int vasum(int count,...){

    int i, arg, result = 0;
    va_list ap;
    va_start(ap, count);
    printf("Address of count is %p, ap value is %p\n", &count, ap);

    for (i=0; i<count; i++){
        arg = va_arg(ap, int);
        result += arg;
        printf("ap value(address) is %p, arg value is %d\n", ap, arg);
    }

    va_end(ap);

    return result;
}

int main(void){
    printf("%d\n",vasum(5,1,2,3,4,5));
    return 0;
}