/*
#include <string.h>
#include <mystdio.h>    // myprintf 함수 사용
#include <UART.h>       // UART_init() 함수 사용
#include "RingBuffer.h"

int main(void){
    char cmd[10];
    uint8_t num;
    RingBuffer rbuf;

    UART_init(9600);

    while (1) {
        myprintf("put/get data: ");
        myscanf("%s %d", cmd, &num);

        if (strcmp(cmd, "put") == 0) {
            if (rbuf.put(num) == true)
                myprintf("Success: put data is %d, datasize is %d\n", num, rbuf.available());
            else
                myprintf("Fail: Buffer is full !!, datasize is %d\n", rbuf.available());
        }
        else if (strcmp(cmd, "get") == 0) {
            if (rbuf.get(&num) == true)
                myprintf("Success: got data is %d, datasize is %d\n", num, rbuf.available());
            else
                myprintf("Fail: Buffer is empty !!, datasize is %d\n", rbuf.available());
        }
    }

    return 0;
}
*/
