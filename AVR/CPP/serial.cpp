#include "Serial.h"

Serial* Serial::active_object = 0;

void Serial::begin(uint16_t baud) {
    cli();
    unsigned int ubrr = (16000000UL / 16 / baud) - 1;
    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)ubrr;

    // 송수신 기능 설정
    UCSR0B = _BV(RXEN0) | _BV(TXEN0);
    // RX 인터럽트 활성화
    UCSR0B |= _BV(RXCIE0);
    // 8bit 데이터, 패리티 없음, 1 stop bit
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);

    active_object = this;
    sei();
}

void Serial::putchar(char c) {
    if (c == '\n') Serial::putchar('\r');
    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = c;
}

char Serial::getchar() {
    uint8_t ch;
    ringBuffer.get(&ch);
    return ch;
}

uint8_t Serial::available(){
    return ringBuffer.available();
}

void Serial::putstring(const char *str) {
    while (*str) {
        putchar(*str++);
    }
}

void Serial::getstring(char* buffer) {
    uint8_t index = 0;
    char c;

    while((c = getchar()) != '\r' && c != '\n'){
        buffer[index++] = c;
        while(!ringBuffer.available());
    }

    /*
    // 이전 버전
    do {
        while(!ringBuffer.available());
        c = getchar();
        buffer[index++] = c;
    } while (c != '\n' && c != '\r'); // 개행 문자로 종료
    */

    buffer[index] = '\0';
}


void Serial::printf(const char *format, ...) {
    va_list ap;
    va_start(ap, format);
    bprintf((char *)PrintBuf, format, ap);
    va_end(ap);
    putstring((char *)PrintBuf);
}

#define ENABLE_UART0_INTERRUPT()   ( UCSR0B |=  (1 << RXCIE0) )
#define DISABLE_UART0_INTERRUPT()  ( UCSR0B &= ~(1 << RXCIE0) )

// 인터럽트 서비스 루틴
ISR(USART_RX_vect) {
    DISABLE_UART0_INTERRUPT();
    uint8_t data = UDR0;
    ENABLE_UART0_INTERRUPT();

    if (Serial::active_object) {
        Serial::active_object->ringBuffer.put(data);
    }
}

/*
ISR(USART_RX_vect) {
    Serial::active_object->putchar('*');  // 수신되면 * 찍어보기
    uint8_t data = UDR0;
    Serial::active_object->ringBuffer.put(data);
}
*/