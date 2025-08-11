#include "Serial.h"
#include "SoftwareSerial.h"
#include <mylib.h>

Serial serial;
SoftwareSerial swserial(2, 3);

#define LWHEELA 9
#define LWHEELB 10
#define RWHEELA 11
#define RWHEELB 12
#define LPWM 5
#define RPWM 6

void initPWM(){
    // OC0A (PD6), OC0B (PD5) 핀을 출력으로 설정
    DDRD |= (1 << PD6) | (1 << PD5);

    // Fast PWM 모드 + Non-inverting 모드 설정
    // WGM02:0 = 011 (Fast PWM)
    // COM0A1:0 = 10 (Non-inverting)
    // COM0B1:0 = 10 (Non-inverting)
    TCCR0A = (1 << COM0A1) | (1 << COM0B1) | (1 << WGM01) | (1 << WGM00);
    TCCR0B = (1 << CS01) | (1 << CS00);  // 분주비 64 (16MHz / 64)

    // 초기 비교 일치값 설정 (속도 0)
    OCR0A = 0;
    OCR0B = 0;
}

void decode(char *cmd) {
    if (my_strcmp(cmd, "FL") == 0) {
        serial.putstring("RCCAR: Turn Front Left.\r\n");
        digitalWrite(LWHEELA, LOW);
        digitalWrite(LWHEELB, LOW);
        digitalWrite(RWHEELA, LOW);
        digitalWrite(RWHEELB, HIGH);
    } else if (my_strcmp(cmd, "FF") == 0) {
        serial.putstring("RCCAR: Go Front Forward.\r\n");
        digitalWrite(LWHEELA, HIGH);
        digitalWrite(LWHEELB, LOW);
        digitalWrite(RWHEELA, LOW);
        digitalWrite(RWHEELB, HIGH);
    } else if (my_strcmp(cmd, "FR") == 0) {
        serial.putstring("RCCAR: Turn Front Right.\r\n");
        digitalWrite(LWHEELA, HIGH);
        digitalWrite(LWHEELB, LOW);
        digitalWrite(RWHEELA, LOW);
        digitalWrite(RWHEELB, LOW);
    } else if (my_strcmp(cmd, "LL") == 0) {
        serial.putstring("RCCAR: Turn Left.\r\n");
        digitalWrite(LWHEELA, LOW);
        digitalWrite(LWHEELB, HIGH);
        digitalWrite(RWHEELA, LOW);
        digitalWrite(RWHEELB, HIGH);
    } else if (my_strcmp(cmd, "ST") == 0) {
        serial.putstring("RCCAR: STOP.\r\n");
        digitalWrite(LWHEELA, LOW);
        digitalWrite(LWHEELB, LOW);
        digitalWrite(RWHEELA, LOW);
        digitalWrite(RWHEELB, LOW);
    } else if (my_strcmp(cmd, "RR") == 0) {
        serial.putstring("RCCAR: Turn Right.\r\n");
        digitalWrite(LWHEELA, HIGH);
        digitalWrite(LWHEELB, LOW);
        digitalWrite(RWHEELA, HIGH);
        digitalWrite(RWHEELB, LOW);
    } else if (my_strcmp(cmd, "BL") == 0) {
        serial.putstring("RCCAR: Turn Backward Left.\r\n");
        digitalWrite(LWHEELA, LOW);
        digitalWrite(LWHEELB, LOW);
        digitalWrite(RWHEELA, HIGH);
        digitalWrite(RWHEELB, LOW);
    } else if (my_strcmp(cmd, "BB") == 0) {
        serial.putstring("RCCAR: Move Backward.\r\n");
        digitalWrite(LWHEELA, LOW);
        digitalWrite(LWHEELB, HIGH);
        digitalWrite(RWHEELA, HIGH);
        digitalWrite(RWHEELB, LOW);
    } else if (my_strcmp(cmd, "BR") == 0) {
        serial.putstring("RCCAR: Turn Backward Right.\r\n");
        digitalWrite(LWHEELA, LOW);
        digitalWrite(LWHEELB, HIGH);
        digitalWrite(RWHEELA, LOW);
        digitalWrite(RWHEELB, LOW);
    } else if (is_digit(cmd[0])) {
        uint8_t speed = str2int(cmd);
        serial.printf("Change Speed to: %d\r\n", speed);
        OCR0A = speed;
        OCR0B = speed;
    }
}

void setup(){
    serial.begin(9600);
    swserial.begin(9600);
    initPWM();  // 타이머 설정 및 PWM 초기화

    pinMode(LWHEELA, OUTPUT);
    pinMode(LWHEELB, OUTPUT);
    pinMode(RWHEELA, OUTPUT);
    pinMode(RWHEELB, OUTPUT);
    pinMode(LPWM, OUTPUT);
    pinMode(RPWM, OUTPUT);

    // 초기 상태: 모든 모터 정지
    digitalWrite(LWHEELA, LOW);
    digitalWrite(LWHEELB, LOW);
    digitalWrite(RWHEELA, LOW);
    digitalWrite(RWHEELB, LOW);
    OCR0A = 0;
    OCR0B = 0;
}

int main(void){
    char cmd[10];

    setup();

    while(1){

        if (serial.available() > 0){
            serial.getstring(cmd);
            swserial.putstring(cmd);
        }
        if (swserial.available() > 0){
            swserial.getstring(cmd);
            decode(cmd);
        }
    }
    return 0;
}


/*
int main(void){
    char cmd[10];
    serial.begin(9600);
    swserial.begin(9600);
    serial.printf("RC CAR Module Test using Software Serial Port \r\n");
    initPWM();

    while (1){
        // AT 명령어를 터미널로부터 입력 받아 HC-06에 명령어 전송
        if(serial.available() > 0){
            serial.getstring(cmd);
            swserial.putstring(cmd);
        }
        // HC-06으로부터 명령을 받아 해석하고 실행
        if(swserial.available() > 0){
            swserial.getstring(cmd);
            serial.printf("CMD : %s\r\n", cmd);
            decode(cmd);
        }
    }
    return 0;
}
*/

/* TEST CODE
#include <avr/io.h>
#include <util/delay.h>
#define F_CPU 16000000UL


// PWM 초기화: D5(OCR0B = ENA), D6(OCR0A = ENB)
void initPWM() {
    DDRD |= (1 << PD5) | (1 << PD6);  // D5, D6 출력

    TCCR0A = (1 << COM0A1) | (1 << COM0B1)
           | (1 << WGM01) | (1 << WGM00);  // Fast PWM, Non-inverting
    TCCR0B = (1 << CS01) | (1 << CS00);    // 분주비 64

    OCR0A = 0;  // 오른쪽 (ENB)
    OCR0B = 0;  // 왼쪽 (ENA)
}

void initMotorPins() {
    DDRB |= (1 << PB1) | (1 << PB2) | (1 << PB3) | (1 << PB4); // D9~D12 출력
}

void goForward(uint8_t speed) {
    // 왼쪽 바퀴 (IN1=HIGH, IN2=LOW)
    PORTB |= (1 << PB1);
    PORTB &= ~(1 << PB2);

    // 오른쪽 바퀴 (IN3=LOW, IN4=HIGH)
    PORTB &= ~(1 << PB3);
    PORTB |= (1 << PB4);

    OCR0A = speed; // 오른쪽 바퀴
    OCR0B = speed; // 왼쪽 바퀴
}

void goBackward(uint8_t speed) {
    // 왼쪽 바퀴 (IN1=LOW, IN2=HIGH)
    PORTB &= ~(1 << PB1);
    PORTB |= (1 << PB2);

    // 오른쪽 바퀴 (IN3=HIGH, IN4=LOW)
    PORTB |= (1 << PB3);
    PORTB &= ~(1 << PB4);

    OCR0A = speed;
    OCR0B = speed;
}

void stopMotors() {
    OCR0A = 0;
    OCR0B = 0;

    // IN핀 모두 LOW (정지)
    PORTB &= ~((1 << PB1) | (1 << PB2) | (1 << PB3) | (1 << PB4));
}

int main(void) {
    initPWM();
    initMotorPins();

    goForward(200);     // 전진
    _delay_ms(3000);

    goBackward(200);    // 후진
    _delay_ms(3000);

    stopMotors();       // 정지

    while (1);          // 무한 대기 (끝)
    return 0;
}
*/