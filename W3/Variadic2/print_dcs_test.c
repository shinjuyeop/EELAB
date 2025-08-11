#include <stdio.h>
#include <stdarg.h>
#include "mylib.h"

int main(void) {
    print_dcs("d", 10);
    print_dcs("dc", 10, 'a');
    print_dcs("dcs", 10, 'a', "hello world");
    return 0;
}
