    #ifndef SOFTWARESERIAL_H
    #define SOFTWARESERIAL_H

    #ifndef F_CPU
    #define F_CPU 16000000UL
    #endif

    #include "Serial.h"           // Serial 클래스를 상속받기 위해
    #include <myArduino.h>        // pinMode, digitalWrite 사용
    #include <util/delay.h>       // _delay 함수 사용
    #include <avr/io.h>
    #include <avr/interrupt.h>

    class SoftwareSerial : public Serial {
    private:
        uint8_t rxPin, txPin;

    public:
        // 생성자: rxPin, txPin 핀번호 설정
        SoftwareSerial(uint8_t, uint8_t);
        
        // SW UART 초기화
        void begin(uint16_t baud);
        
        // SW 단일 문자 송신 (override)
        void putchar(char);

        char getchar();
        
        char read();

        bool available(); 

        // 클래스 생성되면 주소를 저장할 공간
        static SoftwareSerial* active_object;
    };

    #endif // SOFTWARESERIAL_H