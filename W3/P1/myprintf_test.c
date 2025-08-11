#include "mylib.h"
#include "mystdio.h"

int main(void)
{
    int myage = 55;
    char myblood = 'B';
    char myname[] = "Hong Gil Dong";
    int num = -273;

    myprintf("My name is %s\n", myname);
    myprintf("My age is %d\n", myage);
    myprintf("My blood is %c\n", myblood);

    myprintf("%d is 0x%x in hexadecimal form\n", num, num);

    return 0;
}
