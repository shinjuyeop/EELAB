#include <stdio.h>
#include <stdint.h>

int main() {
    uint8_t x = 0x37;  // 0x37 = 55 (10진수)
    uint8_t y = 0x55;  // 0x55 = 85 (10진수)

    printf("x & y: 0x%02X\n", x & y);
    printf("x | y: 0x%02X\n", x | y);
    printf("x ^ y: 0x%02X\n", x ^ y);
    printf("~x: 0x%02X\n", (uint8_t)~x);
    printf("x << 2: 0x%02X\n", x << 2);
    printf("x >> 2: 0x%02X\n", x >> 2);
    printf("x의 4번째 비트 clear: 0x%02X\n", x & ~(1 << 4));
    printf("y의 5번째 비트 set: 0x%02X\n", y | (1 << 5));

    return 0;
}
