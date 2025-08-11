#include <stdio.h>
#include "mylib.h"

int main() {
    char str[20];
    int x = 389;

    I2A(x, str, 10);
    printf("123 in base 10: %s\n", str); // "123"

    I2A(x, str, 16);
    printf("123 in base 16: %s\n", str); // "7b"

    I2A(x, str, 8);
    printf("123 in base 8: %s\n", str);  // "173"

    I2A(x, str, 2);
    printf("123 in base 2: %s\n", str);  // "1111011"
    
    return 0;
}
