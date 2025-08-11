/*
 * p2.c
 *
 * Created: 2025-03-26 오후 4:02:46
 * Author : shinj
 */ 


#include "myArduino.h"
#include <util/delay.h>

void setup() {
	pinMode(13, OUTPUT);  // Arduino Pin 13을 출력 모드로 설정
}

void loop() {
	digitalWrite(13, HIGH);  // LED ON
	_delay_ms(1000);         // 1초 대기
	digitalWrite(13, LOW);   // LED OFF
	_delay_ms(1000);         // 1초 대기
}

int main(void) {
	/* Replace with your application code */
	setup();
	while (1) {
		loop();
	}
}

