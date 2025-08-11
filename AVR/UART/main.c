/*
#include <UART.h>
#include <mystdio.h>
#define BAUDRATE 9600

int main() {
    int num;
    char ch;
    char str[100];

    UART_init(BAUDRATE);

    myprintf("정수 문자 문자열을 입력하세요 (공백으로 구분): ");
    myscanf2("%d %c %s", &num, &ch, str);

    myprintf("입력한 정수: %d\n", num);
    myprintf("입력한 문자: %c\n", ch);
    myprintf("입력한 문자열: %s\n", str);

    return 0;
}
*/
#include <mystdio.h>
#include <UART.h>
#include <avr/interrupt.h>

#define BAUDRATE 9600

#define ENABLE_UART0_INTERRUPT()   ( UCSR0B |=  (1 << RXCIE0) )
#define DISABLE_UART0_INTERRUPT()  ( UCSR0B &= ~(1 << RXCIE0) )

ISR(USART_RX_vect) {
    DISABLE_UART0_INTERRUPT();
    uint8_t data = UDR0;
    myprintf("Interrupt: Received Data is %c\n", data);
    ENABLE_UART0_INTERRUPT();
}

int main(void) {
    UART_init(9600);
    ENABLE_UART0_INTERRUPT();
    sei();  // 글로벌 인터럽트 활성화

    while (1) {
        // 메인 루프는 아무 것도 하지 않음
    }

    return 0;
}
