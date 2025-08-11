/*
 * myArduino.c
 *
 * Created: 2025-03-26 오후 4:42:52
 *  Author: shinj
 */ 

#include "myArduino.h"

typedef struct _arduinopin {
	uint16_t DDRaddr;  // 데이터 방향 레지스터(입출력 설정) 주소
	uint16_t PORTaddr; // 출력 레지스터 주소
	uint16_t PINaddr;  // 입력 레지스터 주소
	uint8_t  BITmask;  // 비트 마스크 (핀 위치)
}ARDUINOPIN;

const ARDUINOPIN ArdPin[] = {
	{ (uint16_t)&DDRD, (uint16_t)&PORTD, (uint16_t)&PIND, (1<<0)}, // Arduino Pin #0
	{ (uint16_t)&DDRD, (uint16_t)&PORTD, (uint16_t)&PIND, (1<<1)}, // Arduino Pin #1
	{ (uint16_t)&DDRD, (uint16_t)&PORTD, (uint16_t)&PIND, (1<<2)}, // Arduino Pin #2
	{ (uint16_t)&DDRD, (uint16_t)&PORTD, (uint16_t)&PIND, (1<<3)}, // Arduino Pin #3
	{ (uint16_t)&DDRD, (uint16_t)&PORTD, (uint16_t)&PIND, (1<<4)}, // Arduino Pin #4
	{ (uint16_t)&DDRD, (uint16_t)&PORTD, (uint16_t)&PIND, (1<<5)}, // Arduino Pin #5
	{ (uint16_t)&DDRD, (uint16_t)&PORTD, (uint16_t)&PIND, (1<<6)}, // Arduino Pin #6
	{ (uint16_t)&DDRD, (uint16_t)&PORTD, (uint16_t)&PIND, (1<<7)}, // Arduino Pin #7
	{ (uint16_t)&DDRB, (uint16_t)&PORTB, (uint16_t)&PINB, (1<<0)}, // Arduino Pin #8
	{ (uint16_t)&DDRB, (uint16_t)&PORTB, (uint16_t)&PINB, (1<<1)}, // Arduino Pin #9
	{ (uint16_t)&DDRB, (uint16_t)&PORTB, (uint16_t)&PINB, (1<<2)}, // Arduino Pin #10
	{ (uint16_t)&DDRB, (uint16_t)&PORTB, (uint16_t)&PINB, (1<<3)}, // Arduino Pin #11
	{ (uint16_t)&DDRB, (uint16_t)&PORTB, (uint16_t)&PINB, (1<<4)}, // Arduino Pin #12
	{ (uint16_t)&DDRB, (uint16_t)&PORTB, (uint16_t)&PINB, (1<<5)}  // Arduino Pin #13
};

void pinMode(uint8_t pin, uint8_t mode)
{
	uint8_t bitmask = ArdPin[pin].BITmask;
	volatile uint8_t *reg = (uint8_t *)ArdPin[pin].DDRaddr;

	if (mode == INPUT) *reg &= ~bitmask;
	else *reg |= bitmask;
}

void digitalWrite(uint8_t pin, uint8_t val)
{
	uint8_t bitmask = ArdPin[pin].BITmask;
	volatile uint8_t *out = (uint8_t *)ArdPin[pin].PORTaddr;

	if (val == LOW) {
		*out &= ~bitmask;
		} else {
		*out |= bitmask;
	}
}

int digitalRead(uint8_t pin)
{
	uint8_t bitmask = ArdPin[pin].BITmask;
	volatile uint8_t *reg = (uint8_t *)ArdPin[pin].PINaddr;

	if (*reg & bitmask) return HIGH;
	return LOW;
}
