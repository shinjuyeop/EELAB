#include <stdio.h>
#include <stdarg.h> // va_list, va_start, va_end, va_arg are defined
#include "mylib.h" // strlen, I2A, putstring functions are defined

char pbuf[256] ; // Print Buffer in which all %? are converted to strings

int myprintf(const char *format, ...) {
    int len = strlen(format);
    va_list ap;
    va_start(ap, format);
    int i = 0;
    int pbuf_index = 0;

    for (i=0; i < len; i++) {
        if (format[i] == '%') {
            i++;
            switch(format[i]) {
                case 'd':
                {
                    ItoA(va_arg(ap, int), pbuf + pbuf_index, 10);
                    while (pbuf[pbuf_index]) pbuf_index++;
                    break;
                }
                case 'c':
                {
                    pbuf[pbuf_index] = va_arg(ap, int);
                    pbuf_index++;
                    break;
                }
                case 'x':
                {
                    ItoA(va_arg(ap, int), pbuf + pbuf_index, 16);
                    while (pbuf[pbuf_index]) pbuf_index++;
                    break;
                }
                case 's':
                {
                    char *str = va_arg(ap, char *);
                    while (*str) {
                        pbuf[pbuf_index++] = *str++;
                    }
                    break;
                }
                    
            }
        }
        else {
            pbuf[pbuf_index] = format[i];
            pbuf_index++;
        }
    }
    pbuf[pbuf_index] = '\0';

    va_end(ap);
    putstring(pbuf) ;
    return len ;
}
