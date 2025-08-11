#include <mystdio.h>   // myprintf, myscanf 함수 사용
#include <avr/io.h>    // uint8_t 타입 정의
#include <UART.h>      // UART_init() 함수 사용
#include <mylib.h>     // strcmp 함수 사용 위해 포함

#define BUFSIZE 4
uint8_t RingBuffer[BUFSIZE];
uint8_t *bufstart, *bufend;

// received and unread data are stored in the buffer
void InitBuffer(){
    bufstart = bufend = RingBuffer;
}

// Check the received buffer and return unread data size
unsigned char BufAvailable(){
    return ((bufend + BUFSIZE - bufstart) % BUFSIZE);
}

uint8_t putBuffer(uint8_t data){
    if (BufAvailable() == (BUFSIZE - 1)) { // Buffer is Full !!!
        myprintf("Err : Buffer is Full. Can't push data %d !!!\n", data);
        return -1;
    } else {
        *bufend++ = data;
        if (bufend == RingBuffer + BUFSIZE)
            bufend = RingBuffer;
        return 0;
    }
}

uint8_t getBuffer(){
    if (!BufAvailable()) { // Buffer is Empty !!!
        myprintf("Err: Buffer is Empty. !!! \n");
        return -1;
    } else {
        uint8_t rxd = *bufstart++;
        // Wrap around the pointer if it reaches the end of buffer
        if (bufstart == RingBuffer + BUFSIZE)
            bufstart = RingBuffer;
        return rxd;
    }
}

void PrintBuf(){
    uint8_t *ptr = bufstart;
    uint8_t i, len = BufAvailable();

    myprintf("Buf Contents (%d) : ", len);
    for (i = 0; i < len; i++) {
        myprintf("%x ", *ptr++);
        if (ptr == (RingBuffer + BUFSIZE)) ptr = RingBuffer;
    }
    myprintf("\n");
}

int main(void){
    char ch, cmd[10];
    uint8_t num;

    UART_init(9600);
    InitBuffer();

    while(1){
        myprintf("put/get data: ");
        myscanf("%s %d", cmd, &num);

        if (strcmp("put", cmd) == 0){
            if (putBuffer(num) != -1){
                myprintf("put data is %d, bufstart: %x, bufend: %x\n", num, bufstart, bufend);
            }
        }
        else if (strcmp("get", cmd) == 0){
            num = getBuffer();
            myprintf("got data is %d, bufstart: %x, bufend: %x\n", num, bufstart, bufend);
        }

        PrintBuf();
    }

    return 0;
}
