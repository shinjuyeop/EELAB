#ifndef RINGBUFFER_H
#define RINGBUFFER_H
#include <avr/io.h>

#define RBUFSIZE 256   // 링 버퍼 크기

class RingBuffer {
private:
    uint8_t buffer[RBUFSIZE];   // 버퍼 배열
    uint8_t bufstart, bufend;   // 오프셋으로 정의

public:
    RingBuffer();                     // 생성자
    uint8_t available(void);          // end - start 값 반환
    bool put(uint8_t);                // 데이터 삽입
    bool get(uint8_t *);              // 데이터 추출
};

#endif
