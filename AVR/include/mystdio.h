#ifndef MYSTDIO_H_
#define MYSTDIO_H_

#ifdef __cplusplus
extern "C"{
#endif
#include <stdarg.h>

void bprintf(char *pbuf, const char *format, va_list ap);
void myprintf(const char *format, ...);
void myscanf(const char *format, ...);
#ifdef __cplusplus
}
#endif
#endif /* MYSTDIO_H_ */