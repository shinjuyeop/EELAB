/* original
#include "Serial.h"
#include "SoftwareSerial.h"
#include <mylib.h>

#define LWHEELA 9
#define LWHEELB 10
#define RWHEELA 11
#define RWHEELB 12
#define LPWM 5
#define RPWM 6

#define LEFT_SENSOR  PC1  // A1
#define CENTER_SENSOR PC0 // A0
#define RIGHT_SENSOR PC2  // A2

Serial serial;
SoftwareSerial swserial(2, 3);

void initPWM(){
    DDRD |= (1 << PD6) | (1 << PD5);  // OC0A, OC0B as output
    TCCR0A = (1 << COM0A1) | (1 << COM0B1) | (1 << WGM01) | (1 << WGM00);
    TCCR0B = (1 << CS01) | (1 << CS00);
    OCR0A = 0;
    OCR0B = 0;
}

void decode(const char* cmd) {
    if (my_strcmp(cmd, "FL") == 0) {
        digitalWrite(LWHEELA, LOW); digitalWrite(LWHEELB, LOW);
        digitalWrite(RWHEELA, LOW); digitalWrite(RWHEELB, HIGH);
    } else if (my_strcmp(cmd, "FF") == 0) {
        digitalWrite(LWHEELA, HIGH); digitalWrite(LWHEELB, LOW);
        digitalWrite(RWHEELA, LOW);  digitalWrite(RWHEELB, HIGH);
    } else if (my_strcmp(cmd, "FR") == 0) {
        digitalWrite(LWHEELA, HIGH); digitalWrite(LWHEELB, LOW);
        digitalWrite(RWHEELA, LOW);  digitalWrite(RWHEELB, LOW);
    } else if (my_strcmp(cmd, "LL") == 0) {
        digitalWrite(LWHEELA, LOW);  digitalWrite(LWHEELB, HIGH);
        digitalWrite(RWHEELA, LOW);  digitalWrite(RWHEELB, HIGH);
    } else if (my_strcmp(cmd, "RR") == 0) {
        digitalWrite(LWHEELA, HIGH); digitalWrite(LWHEELB, LOW);
        digitalWrite(RWHEELA, HIGH); digitalWrite(RWHEELB, LOW);
    } else if (my_strcmp(cmd, "ST") == 0) {
        digitalWrite(LWHEELA, LOW);  digitalWrite(LWHEELB, LOW);
        digitalWrite(RWHEELA, LOW);  digitalWrite(RWHEELB, LOW);
    }
}

void setup(){
    serial.begin(9600);
    swserial.begin(9600);
    initPWM();

    pinMode(LWHEELA, OUTPUT);
    pinMode(LWHEELB, OUTPUT);
    pinMode(RWHEELA, OUTPUT);
    pinMode(RWHEELB, OUTPUT);
    pinMode(LPWM, OUTPUT);
    pinMode(RPWM, OUTPUT);

    DDRC &= ~((1 << LEFT_SENSOR) | (1 << CENTER_SENSOR) | (1 << RIGHT_SENSOR)); // 입력 설정

    decode("ST");  // 초기 정지
    OCR0A = 150;
    OCR0B = 150;
}
                                                   
int main(void){
    char cmd[10];
    setup();

    uint8_t prev_sensor = 2;         // 기본값: 중앙
    uint8_t last_sent_value = 0xFF;  // 블루투스 전송 최적화

    while (1) {
        // 센서 입력 읽기
        uint8_t raw = PINC;
        uint8_t left   = (raw & (1 << PC1)) >> PC1;  // A1
        uint8_t center = (raw & (1 << PC0)) >> PC0;  // A0
        uint8_t right  = (raw & (1 << PC2)) >> PC2;  // A2

        // 3비트로 센서 상태 조합: L-C-R → 비트 2-1-0
        uint8_t sensor_value = (left << 2) | (center << 1) | right;

        // 블루투스로 센서 값 전송 (변경 시에만)
        if (sensor_value != last_sent_value) {
            swserial.putchar(sensor_value);  // 1바이트 전송
            last_sent_value = sensor_value;
        }

        // 센서 상태 기반 주행 제어
        switch(sensor_value) {
            case 7:  // 모두 검정 → 직진, ST 케이스 없애도 됨
                if (prev_sensor == 2 || prev_sensor == 7) {
                    OCR0A = 255; OCR0B = 255;
                    decode("FF");
                } else {
                    OCR0A = 0; OCR0B = 0;
                    decode("ST");
                }
                prev_sensor = sensor_value;
                break;
                
            case 6:  // Left + Center
                OCR0A = 180; OCR0B = 180;
                decode("FL");
                prev_sensor = sensor_value;
                break;
            case 4:  // Left only
                OCR0A = 150; OCR0B = 150;
                decode("LL");
                prev_sensor = sensor_value;
                break;
            case 3:  // Center + Right
                OCR0A = 180; OCR0B = 180;
                decode("FR");
                prev_sensor = sensor_value;
                break;
            case 2:  // Center only
                OCR0A = 255; OCR0B = 255;
                decode("FF");
                prev_sensor = sensor_value;
                break;            
            case 1:  // Right only
                OCR0A = 150; OCR0B = 150;
                decode("RR");
                prev_sensor = sensor_value;
                break;
            case 0:  // 탈선 → 이전 방향으로 회전 시도
                if (prev_sensor == 4 || prev_sensor == 6) {
                    OCR0A = 200; OCR0B = 200;
                    decode("LL");
                } else if (prev_sensor == 1 || prev_sensor == 3) {
                    OCR0A = 200; OCR0B = 200;
                    decode("RR");
                } else if (prev_sensor == 2) {
                    OCR0A = 150; OCR0B = 150;
                    decode("FF");   //
                } else {
                    OCR0A = 0; OCR0B = 0;
                    decode("ST");
                }
                break;

            default:  // 예외
                OCR0A = 0; OCR0B = 0;
                decode("ST");
                break;
        }

        _delay_ms(10);  // 주기 지연, 줄이면 빠른 피드백 가능
    }

    return 0;
}
*/

#include "Serial.h"
#include "SoftwareSerial.h"
#include <mylib.h>

#define LWHEELA 9
#define LWHEELB 10
#define RWHEELA 11
#define RWHEELB 12
#define LPWM 5
#define RPWM 6

#define LEFT_SENSOR  PC1  // A1
#define CENTER_SENSOR PC0 // A0
#define RIGHT_SENSOR PC2  // A2

Serial serial;
SoftwareSerial swserial(2, 3);

void initPWM(){
    DDRD |= (1 << PD6) | (1 << PD5);  // OC0A, OC0B as output
    TCCR0A = (1 << COM0A1) | (1 << COM0B1) | (1 << WGM01) | (1 << WGM00);
    TCCR0B = (1 << CS01) | (1 << CS00);
    OCR0A = 0;
    OCR0B = 0;
}

void decode(const char* cmd) {
    if (my_strcmp(cmd, "FL") == 0) {
        digitalWrite(LWHEELA, LOW); digitalWrite(LWHEELB, LOW);
        digitalWrite(RWHEELA, LOW); digitalWrite(RWHEELB, HIGH);
    } else if (my_strcmp(cmd, "FF") == 0) {
        digitalWrite(LWHEELA, HIGH); digitalWrite(LWHEELB, LOW);
        digitalWrite(RWHEELA, LOW);  digitalWrite(RWHEELB, HIGH);
    } else if (my_strcmp(cmd, "FR") == 0) {
        digitalWrite(LWHEELA, HIGH); digitalWrite(LWHEELB, LOW);
        digitalWrite(RWHEELA, LOW);  digitalWrite(RWHEELB, LOW);
    } else if (my_strcmp(cmd, "LL") == 0) {
        digitalWrite(LWHEELA, LOW);  digitalWrite(LWHEELB, HIGH);
        digitalWrite(RWHEELA, LOW);  digitalWrite(RWHEELB, HIGH);
    } else if (my_strcmp(cmd, "RR") == 0) {
        digitalWrite(LWHEELA, HIGH); digitalWrite(LWHEELB, LOW);
        digitalWrite(RWHEELA, HIGH); digitalWrite(RWHEELB, LOW);
    } else if (my_strcmp(cmd, "ST") == 0) {
        digitalWrite(LWHEELA, LOW);  digitalWrite(LWHEELB, LOW);
        digitalWrite(RWHEELA, LOW);  digitalWrite(RWHEELB, LOW);
    }
}

void setup(){
    serial.begin(9600);
    swserial.begin(9600);
    initPWM();

    pinMode(LWHEELA, OUTPUT);
    pinMode(LWHEELB, OUTPUT);
    pinMode(RWHEELA, OUTPUT);
    pinMode(RWHEELB, OUTPUT);
    pinMode(LPWM, OUTPUT);
    pinMode(RPWM, OUTPUT);

    DDRC &= ~((1 << LEFT_SENSOR) | (1 << CENTER_SENSOR) | (1 << RIGHT_SENSOR)); // 입력 설정

    decode("ST");  // 초기 정지
    OCR0A = 255;
    OCR0B = 255;
}
                                                   
int main(void){
    char cmd[10];
    setup();

    uint8_t prev_sensor = 2;         // 기본값: 중앙
    uint8_t last_sent_value = 0xFF;  // 블루투스 전송 최적화

    while (1) {
        // 센서 입력 읽기
        uint8_t raw = PINC;
        uint8_t left   = (raw & (1 << PC1)) >> PC1;  // A1
        uint8_t center = (raw & (1 << PC0)) >> PC0;  // A0
        uint8_t right  = (raw & (1 << PC2)) >> PC2;  // A2

        // 3비트로 센서 상태 조합: L-C-R → 비트 2-1-0
        uint8_t sensor_value = (left << 2) | (center << 1) | right;

        // 블루투스로 센서 값 전송 (변경 시에만)
        if (sensor_value != last_sent_value) {
            swserial.putchar(sensor_value);  // 1바이트 전송
            last_sent_value = sensor_value;
        }

        // 센서 상태 기반 주행 제어
        switch(sensor_value) {
            case 7:  // 모두 검정 → 직진, ST 케이스 없애도 됨
                if (prev_sensor == 2 || prev_sensor == 7) { // prev_sensor == 7 삭제시 들었을 때 진행 X
                    OCR0A = 255; OCR0B = 255;
                    decode("FF");
                } else {
                    OCR0A = 0; OCR0B = 0;
                    decode("ST");
                }
                prev_sensor = sensor_value;
                break;
                
            case 6:  // Left + Center
                OCR0A = 200; OCR0B = 100; // 회전 속도를 높이기 위해
                decode("FF");
                prev_sensor = sensor_value;
                break;
            case 4:  // Left only
                OCR0A = 200; OCR0B = 200;
                decode("FL");
                prev_sensor = sensor_value;
                break;
            case 3:  // Center + Right
                OCR0A = 200; OCR0B = 100; // 회전 속도를 높이기 위해해
                decode("FF");
                prev_sensor = sensor_value;
                break;
            case 2:  // Center only
                OCR0A = 255; OCR0B = 255;
                decode("FF");
                prev_sensor = sensor_value;
                break;            
            case 1:  // Right only
                OCR0A = 200; OCR0B = 200;
                decode("FR");
                prev_sensor = sensor_value;
                break;
            case 0:  // 이탈 → 이전 방향으로 회전 시도
                if (prev_sensor == 4 || prev_sensor == 6) {
                    OCR0A = 255; OCR0B = 255;
                    decode("LL");
                } else if (prev_sensor == 1 || prev_sensor == 3) {
                    OCR0A = 255; OCR0B = 255;
                    decode("RR");
                } else if (prev_sensor == 2) {
                    OCR0A = 150; OCR0B = 150;
                    decode("FF");   // 직진 후 이탈 시 직진 유지 (삭제하는게 좋을 수도)
                } else {
                    OCR0A = 0; OCR0B = 0;
                    decode("ST");
                }
                break;

            default:  // 예외
                OCR0A = 0; OCR0B = 0;
                decode("ST");
                break;
        }
        _delay_ms(5);  // 주기 지연, 줄이면 빠른 피드백 가능
    }

    return 0;
}

/* 기본 이동만
int main(void){
    setup();

    uint8_t prev_sensor = 2;

        while (1) {
            uint8_t raw = PINC;
            uint8_t left   = (raw & (1 << PC1)) >> PC1;
            uint8_t center = (raw & (1 << PC0)) >> PC0;
            uint8_t right  = (raw & (1 << PC2)) >> PC2;

            uint8_t sensor_value = (left << 2) | (center << 1) | right;

            switch(sensor_value) {
                case 7:  // 모두 감지 → 정지
                    OCR0A = 0; OCR0B = 0;
                    decode("ST");
                    break;

                case 4:  // Left only
                case 6:  // Left + Center
                    OCR0A = 150; OCR0B = 150;
                    decode("FL");
                    prev_sensor = sensor_value;
                    break;

                case 2:  // Center only
                    OCR0A = 120; OCR0B = 120;
                    decode("FF");
                    prev_sensor = sensor_value;
                    break;

                case 3:  // Center + Right
                case 1:  // Right only
                    OCR0A = 150; OCR0B = 150;
                    decode("FR");
                    prev_sensor = sensor_value;
                    break;

                case 0:  // 아무것도 감지 안됨
                    if (prev_sensor == 4 || prev_sensor == 6) {
                        OCR0A = 150; OCR0B = 150;
                        decode("LL");
                    } else if (prev_sensor == 1 || prev_sensor == 3) {
                        OCR0A = 150; OCR0B = 150;
                        decode("RR");
                    } else {
                        OCR0A = 0; OCR0B = 0;
                        decode("ST");
                    }
                    break;

                default:
                    OCR0A = 0; OCR0B = 0;
                    decode("ST");
                    break;
            }
            _delay_ms(10);
        }
    return 0;
}
*/
