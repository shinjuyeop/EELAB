#ifndef myArduino_H_
#define myArduino_H_

#ifdef __cplusplus
extern "C"{
#endif

#include <stddef.h>  // uint8_t 타입이 정의됨

#ifndef F_CPU
#define F_CPU 16000000L
#endif

#include <avr/io.h>

#define HIGH 0x1
#define LOW 0x0

#define INPUT 0
#define OUTPUT 1
#define INPUT_PULLUP 2

void pinMode(uint8_t pin, uint8_t mode);
void digitalWrite(uint8_t pin, uint8_t val);
int digitalRead(uint8_t pin);

#ifdef __cplusplus
}
#endif

#endif /* myArduino_H_ */