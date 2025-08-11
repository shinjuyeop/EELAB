/*
 * p4.c
 *
 * Created: 2025-03-26 오후 4:42:01
 * Author : shinj
 */ 

#include "myArduino.h"
#include <util/delay.h>

#define TX_PIN 3
#define BIT_DELAY 104

void Serial_Tx(uint8_t data) {
	// Start Bit (LOW)
	digitalWrite(TX_PIN, LOW);
	_delay_us(BIT_DELAY);

	// 8-bit Data (LSB First)
	for (uint8_t i = 0; i < 8; i++) {
		if (data & (1 << i)) {
			digitalWrite(TX_PIN, HIGH);
			} else {
			digitalWrite(TX_PIN, LOW);
		}
		_delay_us(BIT_DELAY);
	}

	// Stop Bit (HIGH)
	digitalWrite(TX_PIN, HIGH);
	_delay_us(BIT_DELAY);
}

int main(void)
{
    uint8_t ch = 0x45;  // 데이터: 0x45 (0100 0101)

    pinMode(TX_PIN, OUTPUT);  // TX 핀을 출력으로 설정

    while(1){
        Serial_Tx(ch);  // 데이터 전송
        _delay_ms(10);  // 10ms 간격으로 전송 반복
    }
    return 0;
}

