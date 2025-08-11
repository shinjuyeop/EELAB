/*
 * p1.c
 *
 * Created: 2025-03-26 오후 3:47:04
 * Author : shinj
 */ 

#include <avr/io.h>
#include <util/delay.h>

int main(void) {
	// 핀 11번 (PB3)을 출력으로 설정
	DDRB |= (1 << DDB3);
	
	// 핀 12번 (PB4)을 입력으로 설정
	DDRB &= ~(1 << DDB4);
	
	// 풀업 저항 활성화 (외부 풀업이 없을 경우)
	PORTB |= (1 << PB4);
	
	while (1) {
		// 핀 12번의 입력 값 읽기
		if (bit_is_clear(PINB, PB4)) {
			// 스위치가 눌린 경우 (LOW), LED 켜기 (HIGH)
			PORTB |= (1 << PB3);
			} else {
			// 스위치가 눌리지 않은 경우 (HIGH), LED 끄기 (LOW)
			PORTB &= ~(1 << PB3);
		}
		
		// 100ms 지연
		_delay_ms(100);
	}
	
	return 0;
}
