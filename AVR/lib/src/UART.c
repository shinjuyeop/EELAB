#include <avr/io.h>

// UART 초기화 함수
void UART_init(unsigned int baud)
{
    unsigned int ubrr = (16000000 / baud / 16) - 1;

    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)(ubrr & 0xFF);

    // 송수신 기능 설정 (TXEN0, RXEN0 비트 설정)
    UCSR0B = _BV(RXEN0) | _BV(TXEN0);

    // 비동기, 패리티 없음, 8bit data, 1bit stop bit
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

// 1 바이트 전송 함수 (putchar 대체)
void UART_putchar(unsigned char data)
{
    // 송신 버퍼가 빌 때까지 대기
    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = data;

    // 개행 문자일 경우 '\r' 추가 전송
    if (data == '\n')
        UART_putchar('\r');
}

// 1 바이트 수신 함수 (getchar 대체)
unsigned char UART_getchar(void)
{
    // 수신 버퍼에 데이터가 들어올 때까지 대기
    while (!(UCSR0A & (1 << RXC0)));
    return UDR0;
}

// 문자열 수신 함수 (gets 대체)
void UART_getstring(unsigned char *ptr)
{
    char ch;
    while ((ch = UART_getchar()) != '\r' && (ch != '\n')) {
        *ptr++ = ch;
        // Echo the received char to PC monitor
        UART_putchar(ch);
    }
    *ptr = '\0';
    // After getting all string, send a new line to PC
    UART_putchar('\n');
}

// 문자열 송신 함수 (puts 대체)
void UART_putstring(unsigned char *str)
{
    while (*str)
        UART_putchar(*str++);
}

unsigned char UART_Available(void) {
    // UCSR0A 레지스터의 RXC0 비트가 1이면 수신 버퍼에 데이터가 들어온 상태
    return (UCSR0A & (1 << RXC0)) ? 1 : 0;
}