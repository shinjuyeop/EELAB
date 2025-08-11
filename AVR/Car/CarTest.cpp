#include <stdio.h>
#include "Car.h"

int main() {
    Car myCar;
    myCar.setSpeed(100);
    printf("Speed: %d\n", myCar.getSpeed());

    myCar.setSpeed(-20);  // 잘못된 값
    printf("Speed: %d\n", myCar.getSpeed());

    return 0;
}
