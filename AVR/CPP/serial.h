#ifndef SERIAL_H
#define SERIAL_H

#include <avr/io.h>
#include "RingBuffer.h"      // 링 버퍼 클래스 사용
#include <avr/interrupt.h>   // ISR(USART_RX_vect) 사용
#include "mystdio.h"         // bprintf 함수 사용
#include <stdarg.h>          // printf 함수의 va_list 사용

#define BUFSIZE 64

class Serial {
private:
    uint8_t PrintBuf[BUFSIZE];

public:
    RingBuffer ringBuffer;     // public으로 선언되어 put, get 함수에서 사용됨

    virtual void begin(uint16_t baud);          // UART 초기화
    virtual void putchar(char c);               // 단일 문자 송신
    char getchar();                             // 단일 문자 수신
    void putstring(const char *str);            // 문자열 송신
    void getstring(char *buffer);               // 문자열 수신
    void printf(const char *format, ...);       // 포맷된 문자열 출력
    uint8_t available();                        // 수신 가능 데이터 수

    static Serial* active_object;               // 인터럽트 서비스 루틴용 전역 포인터
};

#endif // SERIAL_H
