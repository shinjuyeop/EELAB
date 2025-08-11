/*
#include <SWserial.h>
#include <mystdio.h>    // bprintf 함수 사용
#include <UART.h>       // UART_init 함수 사용
#include <stdarg.h>     // va_list 인자 타입 정의

char pbuf[20];

void printf(const char *format, ...)
{
    va_list ap;
    va_start(ap, format);
    bprintf(pbuf, format, ap);  // rc is a length of filled buff
    va_end(ap);
    UART_putstring(pbuf);
}

int main(void)
{
    uint8_t age = 23;
    uint8_t blood = 'O';
    char name[] = "Shin Ju Yeop";

    UART_init(9600);

    printf("My name is %s, Age is %d, Blood is %c\n", name, age, blood);
    while(1);
}
*/

