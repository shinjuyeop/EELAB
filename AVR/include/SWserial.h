#ifndef SWSERIAL_H_
#define SWSERIAL_H_

#ifdef __cplusplus
extern "C"{
#endif

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>          // Device specifics.
#include <avr/interrupt.h>   // ISR() 함수 사용
#include <util/delay.h>      // _delay_us 함수 사용용

void SWU_init(void);
void SWU_putchar(const unsigned char c);
unsigned char SWU_getchar(void);
unsigned char SWU_available(void);

void SWU_putstring(const unsigned char *data);

#ifdef __cplusplus
}
#endif
#endif /* SWSERIAL_H_ */