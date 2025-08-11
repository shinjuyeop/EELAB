#ifndef UART_H_
#define UART_H_

#ifdef __cplusplus
extern "C"{
#endif

void UART_init(unsigned int);
unsigned char UART_getchar(void);
void UART_putchar(unsigned char);
unsigned char UART_Available(void);
void UART_putstring(unsigned char *);
void UART_getstring(unsigned char *);

#ifdef __cplusplus
}
#endif
#endif /* UART_H_ */

