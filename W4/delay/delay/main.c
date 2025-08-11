/*
 * delay.c
 *
 * Created: 2025-03-26 오후 4:25:26
 * Author : shinj
 */ 

#define F_CPU 16000000UL// CPU Clock Speed
#define BIT_DELAY 100// usec degree
#include <avr/io.h>
#include <util/delay.h>
int main(void)
{
	/* Replace with your application code */
	PORTC = 0x00;// Before Delay Routine
	_delay_us(BIT_DELAY);
	PORTC = 0x01;// After Delay Routine
	while (1)
	{
	}
}