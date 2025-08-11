/*p4
#include "Serial.h"

Serial serial;

void setup() {
    serial.begin(9600);  // UART 초기화 및 Baud rate 설정
    serial.printf("Serial Class Test Program \r\n");
}

int main(void) {
    char buffer[50];
    setup();

    while (1) {
        serial.putstring("Send a message: ");
        serial.getstring(buffer);
        serial.putstring("\r\nYou sent: ");
        serial.putstring(buffer);
        serial.putchar('\r');
    }

    return 0;
}
*/

/*p5
#include "Serial.h"
#include "SoftwareSerial.h"

Serial serial;
SoftwareSerial swserial(2, 3);  // rxPin = 2, txPin = 3

void setup() {
    serial.begin(9600);
    swserial.begin(9600);

    serial.printf("This terminal is connected to UART \n");
    swserial.printf("This terminal is connected to SWUART \n");
}

void loop(void) {
    if (serial.available() > 0) {
        swserial.putchar(serial.getchar());
    }

    if (swserial.available() > 0) {
        serial.putchar(swserial.getchar());
    }
}

int main(void) {
    setup();
    while (1) loop();
    return 0;
}
*/

/*W9 P0
#include "Serial.h"
#include "SoftwareSerial.h"

Serial serial;
SoftwareSerial swserial(2,3);

int main(void){
    char cmd[10];

    serial.begin(9600);
    swserial.begin(9600);
    serial.printf("Bluetooth Module Test using Software Serial Port \r");

    while (1){
        // AT 명령어를 터미널로부터 입력받아 HC-06에 명령어 전송
        if(serial.available() > 0){
            serial.getstring(cmd);  // 여기서 입력 대기 (엔터까지)
            serial.printf("%s\r", cmd);  // 받은 문자열 출력
            swserial.putstring(cmd);
        }
        // HC-06으로부터 명령에 대한 응답이 오면 터미널로 출력
        if(swserial.available() > 0){
            serial.putchar(swserial.getchar());
        }
    }
    return 0;
}
*/

/*
#include "Serial.h"
#include "SoftwareSerial.h"
#include <mylib.h>

Serial serial;
SoftwareSerial swserial(2, 3);

void decode(char *cmd) {
    if (my_strcmp(cmd, "FL") == 0) {
        serial.putstring("RCCAR: Turn Front Left.\r\n");
    } else if (my_strcmp(cmd, "FF") == 0) {
        serial.putstring("RCCAR: Go Front Forward.\r\n");
    } else if (my_strcmp(cmd, "FR") == 0) {
        serial.putstring("RCCAR: Turn Front Right.\r\n");
    } else if (my_strcmp(cmd, "LL") == 0) {
        serial.putstring("RCCAR: Turn Left.\r\n");
    } else if (my_strcmp(cmd, "ST") == 0) {
        serial.putstring("RCCAR: STOP.\r\n");
    } else if (my_strcmp(cmd, "RR") == 0) {
        serial.putstring("RCCAR: Turn Right.\r\n");
    } else if (my_strcmp(cmd, "BL") == 0) {
        serial.putstring("RCCAR: Turn Backward Left.\r\n");
    } else if (my_strcmp(cmd, "BB") == 0) {
        serial.putstring("RCCAR: Move Backward.\r\n");
    } else if (my_strcmp(cmd, "BR") == 0) {
        serial.putstring("RCCAR: Turn Backward Right.\r\n");
    } else {
        int speed = str2int(cmd);
        serial.printf("Change Speed to: %d\r\n", speed);
    }
}


int main(void) {
    char cmd[10];

    // UART 초기화 및 Baud Rate 설정
    serial.begin(9600);
    swserial.begin(9600);
    serial.printf("RC CAR Module Test using Software Serial Port \r\n");

    while (1) {
        // AT 명령어를 터미널로부터 입력받아 HC-06에 명령어 전송
        if (serial.available() > 0) {
            serial.getstring(cmd);
            swserial.putstring(cmd);
        }
        // HC-06으로부터 명령을 받아 해석하고 실행
        if (swserial.available() > 0) {
            swserial.getstring(cmd);
            serial.printf("CMD: %s\r\n", cmd);
            decode(cmd);
        }
    }

    return 0;
}
*/

/*W10
#include "Serial.h"
#include "SoftwareSerial.h"
#include <mylib.h>

Serial serial;
SoftwareSerial swserial(2, 3);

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
    } else if (my_strcmp(cmd, "FF") == 0) {
        serial.putstring("RCCAR: Go Front Forward.\r\n");
    } else if (my_strcmp(cmd, "FR") == 0) {
        serial.putstring("RCCAR: Turn Front Right.\r\n");
    } else if (my_strcmp(cmd, "LL") == 0) {
        serial.putstring("RCCAR: Turn Left.\r\n");
    } else if (my_strcmp(cmd, "ST") == 0) {
        serial.putstring("RCCAR: STOP.\r\n");
    } else if (my_strcmp(cmd, "RR") == 0) {
        serial.putstring("RCCAR: Turn Right.\r\n");
    } else if (my_strcmp(cmd, "BL") == 0) {
        serial.putstring("RCCAR: Turn Backward Left.\r\n");
    } else if (my_strcmp(cmd, "BB") == 0) {
        serial.putstring("RCCAR: Move Backward.\r\n");
    } else if (my_strcmp(cmd, "BR") == 0) {
        serial.putstring("RCCAR: Turn Backward Right.\r\n");
    } else if (is_digit(cmd[0])){
        uint8_t speed = str2int(cmd);
        serial.printf("Change Speed to: %d\r\n", speed);
        OCR0A = speed;
        OCR0B = speed;
    }
}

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

/*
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

/*W12 Infrared
#include <avr/io.h>
#include <util/delay.h>

void sendString(const char* str) {
    while (*str) {
        while (!(UCSR0A & (1 << UDRE0)));
        UDR0 = *str++;
    }
}

int main(void) {
    // A0 (PC0)를 입력으로 설정
    DDRC &= ~(1 << PC0);

    // 시리얼 초기화
    UBRR0H = 0;
    UBRR0L = 103;  // 9600bps @ 16MHz
    UCSR0B = (1 << TXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);

    while (1) {
        if (PINC & (1 << PC0)) {
            sendString("Received Data is 1\r\n");
        } else {
            sendString("Received Data is 0\r\n");
        }
        _delay_ms(1000);
    }
}
*/

#include <avr/io.h>
#include <util/delay.h>

#define F_CPU 16000000UL
#define IR_SENSOR PC0  // A0 핀

void initPWM() {
    DDRD |= (1 << PD5) | (1 << PD6);
    TCCR0A = (1 << COM0A1) | (1 << COM0B1)
           | (1 << WGM01) | (1 << WGM00);
    TCCR0B = (1 << CS01) | (1 << CS00);
    OCR0A = 0;
    OCR0B = 0;
}

void initMotorPins() {
    DDRB |= (1 << PB1) | (1 << PB2) | (1 << PB3) | (1 << PB4);
}

void goForward(uint8_t speed) {
    PORTB |= (1 << PB1); PORTB &= ~(1 << PB2);
    PORTB &= ~(1 << PB3); PORTB |= (1 << PB4);
    OCR0A = speed;
    OCR0B = speed;
}

void goBackward(uint8_t speed) {
    PORTB &= ~(1 << PB1); PORTB |= (1 << PB2);
    PORTB |= (1 << PB3); PORTB &= ~(1 << PB4);
    OCR0A = speed;
    OCR0B = speed;
}

void stopMotors() {
    OCR0A = 0;
    OCR0B = 0;
    PORTB &= ~((1 << PB1) | (1 << PB2) | (1 << PB3) | (1 << PB4));
}

// HIGH = 검정, LOW = 흰색
uint8_t isBlack() {
    return (PINC & (1 << IR_SENSOR)) ? 1 : 0;
}

// 이동 함수: 처음 ignore_ms 동안은 센서 무시
// 이후 검정 감지되면 즉시 정지 + 3초 대기
void driveUntilBlack(void (*driveFunc)(uint8_t), uint8_t speed, uint16_t total_ms, uint16_t ignore_ms) {
    uint16_t elapsed = 0;
    const uint16_t step = 10;

    driveFunc(speed);

    while (elapsed < total_ms) {
        if (elapsed >= ignore_ms && isBlack()) {
            stopMotors();
            _delay_ms(3000);  // 검정 감지되면 정지 후 3초 대기
            return;
        }
        _delay_ms(step);
        elapsed += step;
    }

    stopMotors();  // 검정 감지 안 됐으면 그냥 정지
}

int main(void) {
    initPWM();
    initMotorPins();
    DDRC &= ~(1 << IR_SENSOR);  // A0 입력

    while (1) {
        driveUntilBlack(goForward, 120, 3000, 500);   // 0.5초 무시
        driveUntilBlack(goBackward, 120, 3000, 500);  // 0.5초 무시
    }
}
