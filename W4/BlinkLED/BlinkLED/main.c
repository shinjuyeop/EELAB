/*
 * BlinkLED.c
 *
 * Created: 2025-03-25 오후 3:27:41
 * Author : shinj
 */ 

#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
	/* Replace with your application code */
	DDRB = 0x20; // Set Port B.5 to an output
	while (1)
	{
		// Port B.5 에 1을 출력
		PORTB = 0x20;
		// 500 msec 지연
		_delay_ms(2000);
		// Port B.5 에 0을 출력
		PORTB = 0x00;
		// 500 msec 지연
		_delay_ms(2000);
	}
}
