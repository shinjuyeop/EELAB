#include "myArduino.h"

typedef struct _arduinopin {
    volatile uint8_t *DDRaddr;
    volatile uint8_t *PORTaddr;
    volatile uint8_t *PINaddr;
    uint8_t BITmask;
} ARDUINOPIN;

const ARDUINOPIN ArdPin[] = {
    { &DDRD, &PORTD, &PIND, (1<<0) },  // D0
    { &DDRD, &PORTD, &PIND, (1<<1) },  // D1
    { &DDRD, &PORTD, &PIND, (1<<2) },  // D2
    { &DDRD, &PORTD, &PIND, (1<<3) },  // D3
    { &DDRD, &PORTD, &PIND, (1<<4) },  // D4
    { &DDRD, &PORTD, &PIND, (1<<5) },  // D5
    { &DDRD, &PORTD, &PIND, (1<<6) },  // D6
    { &DDRD, &PORTD, &PIND, (1<<7) },  // D7
    { &DDRB, &PORTB, &PINB, (1<<0) },  // D8
    { &DDRB, &PORTB, &PINB, (1<<1) },  // D9
    { &DDRB, &PORTB, &PINB, (1<<2) },  // D10
    { &DDRB, &PORTB, &PINB, (1<<3) },  // D11
    { &DDRB, &PORTB, &PINB, (1<<4) },  // D12
    { &DDRB, &PORTB, &PINB, (1<<5) }   // D13
};

void pinMode(uint8_t pin, uint8_t mode)
{
	uint8_t bitmask = ArdPin[pin].BITmask;
	volatile uint8_t *dreg = (uint8_t *)ArdPin[pin].DDRaddr;
    volatile uint8_t *preg = (uint8_t *)ArdPin[pin].PORTaddr;

	if (mode == OUTPUT) {
        *dreg |= bitmask;
    }
    else {
        *dreg &= ~bitmask;
        if (mode == INPUT_PULLUP)
            *preg |= bitmask;
    }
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
