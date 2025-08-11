#include "Car.h"

void Car::setSpeed(int s) {
    if (s < 0) {
        printf("Err: Invalid speed value \n");
        return;
    }
    speed = s;
}

int Car::getSpeed() {
    return speed;
}
