#include <stdarg.h> // va_list, va_start, va_end, va_arg are defined
#include "mylib.h" // strlen, I2A, putstring functions are defined
#include "UART.h"

void bprintf(char *pbuf, const char *format, va_list ap){
    int len = strlen(format);
    int i = 0;
    int index = 0;
    for (i=0; i < len; i++) {
        if (format[i] == '%') {
            i++;
            switch(format[i]) {
                case 'd':
                {
                    ItoA(va_arg(ap, int), pbuf + index, 10);
                    while (pbuf[index]) index++;
                    break;
                }
                case 'c':
                {
                    pbuf[index] = va_arg(ap, int);
                    index++;
                    break;
                }
                case 'x':
                {
                    ItoA(va_arg(ap, int), pbuf + index, 16);
                    while (pbuf[index]) index++;
                    break;
                }
                case 's':
                {
                    char *str = va_arg(ap, char *);
                    while (*str) {
                        pbuf[index++] = *str++;
                    }
                    break;
                }   
            }
        }
        else {
            pbuf[index] = format[i];
            index++;
        }
    }
    pbuf[index] = '\0';
}

static char pbuf[64] ; // Print Buffer in which all %? are converted to strings

void myprintf(const char *format, ...) {
    va_list ap;
    va_start(ap, format);
    bprintf(pbuf, format, ap);
    va_end(ap);
    
    UART_putstring(pbuf) ;
}
