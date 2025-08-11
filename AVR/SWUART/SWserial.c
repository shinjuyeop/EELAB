#include <mystdio.h>
#include <myArduino.h>
#include "SWserial.h"

// Circular buffer control routine
#define BUFSIZE 128
static char SWU_buffer[BUFSIZE];
static char *bufstart, *bufend;

// Circular buffer initialization
void InitBuffer() {
    bufstart = bufend = SWU_buffer;
}

#define ONEHALFTIME 156
#define ONEBITTIME 104

#define RX_Pin 2
#define TX_pin 3

#define DISABLE_EXT0_INTERRUPT()   EIMSK &= ~(1 << INT0)
#define ENABLE_EXT0_INTERRUPT()    EIMSK |= (1 << INT0)
#define CLEAR_EXT0_INTERRUPT()     EIFR |= (1 << INTF0)

// External Interrupt Service Routine
ISR(INT0_vect)
{
    uint8_t data = 0;

    DISABLE_EXT0_INTERRUPT();
    _delay_us(ONEHALFTIME);

    for (uint8_t i = 0; i < 8; i++) {
        data >>= 1;
        if (PIND & (1 << PIND2))
            data |= 0x80;
        _delay_us(ONEBITTIME);
    }

    *bufend++ = data;
    if (bufend == SWU_buffer + BUFSIZE)
        bufend = SWU_buffer;

    CLEAR_EXT0_INTERRUPT();
    ENABLE_EXT0_INTERRUPT();
}

// Function to initialize the software UART
void SWU_init(void) {
    InitBuffer();
    DDRD |= (1 << TX_pin);
    DDRD |= (1 << PORTD4);                // PD4 출력 설정
    PORTD |= (1 << PORTD2);               // Pull-up
    EICRA |= (1 << ISC01);                // Falling edge
    EIMSK |= (1 << INT0);                 // INT0 활성화
}

// Check the received buffer and return unread data size
unsigned char SWU_available() {
    return (bufend >= bufstart) ? (bufend - bufstart) : (bufend - bufstart + BUFSIZE);
}

// Only read when data in buffer is available
unsigned char SWU_getchar(void) {
    unsigned char rxd = *bufstart++;
    if (bufstart == SWU_buffer + BUFSIZE)
        bufstart = SWU_buffer;
    return rxd;
}

void SWU_putchar(const unsigned char data) {
    unsigned char txdata = data;

    // Start bit
    PORTD &= ~(1 << TX_pin);         // TX 핀 LOW
    _delay_us(ONEBITTIME);

    // 8 Data bits (LSB first)
    for (uint8_t i = 0; i < 8; i++) {
        if (txdata & 0x01)
            PORTD |= (1 << TX_pin);  // 1이면 HIGH
        else
            PORTD &= ~(1 << TX_pin); // 0이면 LOW

        txdata >>= 1;
        _delay_us(ONEBITTIME);
    }

    // Stop bit
    PORTD |= (1 << TX_pin);          // TX 핀 HIGH
    _delay_us(ONEBITTIME);
}

void SWU_putstring(const unsigned char *data) {
    while (*data != '\0') {
        SWU_putchar(*data++);
    }
}