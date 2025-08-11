/*
 * p3.c
 *
 * Created: 2025-03-26 오후 4:36:47
 * Author : shinj
 */ 

#define F_CPU 16000000UL// CPU Clock Speed
#define BAUDRATE 9600
#define BIT_DELAY F_CPU/BAUDRATE/16

#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
	/* Replace with your application code */
	DDRC |= (1<<0);// Set PORTC BIT0 to OUTPUT
	PORTC |= 0x01 ;// Set PORTC BIT0 to HIGH
	while (1)
	{
		PORTC ^= 0x01;// Complement the Bit C0
		_delay_us(BIT_DELAY);
	}
}