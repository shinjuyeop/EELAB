#include "SWserial.h"
#include <mystdio.h>       // myprintf 함수 사용
#include <myArduino.h>     // pinMode, digitalWrite, digitalRead 사용
#include <UART.h>          // UART_init 함수 사용

int main(void)
{
    char ch;
    char cmd[20];

    cli();                // 전체 인터럽트 비활성화
    UART_init(9600);      // UART0 초기화
    SWU_init();           // 소프트웨어 UART 초기화
    sei();                // 전체 인터럽트 활성화

    pinMode(13, OUTPUT);         // LED 핀 설정
    digitalWrite(13, LOW);       // LED OFF
    myprintf("Software Serial Test \n");

    while(1)
    {
        if(SWU_available()) {
            ch = SWU_getchar();
            PORTB ^= (1 << 5);          
            SWU_putchar(ch);            // 송신 (echo)
        
            myprintf("Receive data is %c\n", ch);
        }
        

        if(UART_Available()) {
            UART_getstring(cmd);       // PC에서 받은 문자열 읽기
            SWU_putstring(cmd);        // SWUART로 전송
            SWU_putstring("\r\n");     // 줄바꿈
        }
    }

    return 0;
}