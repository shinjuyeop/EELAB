#ifndef CAR_H
#define CAR_H

#include <stdio.h>

class Car {
private:
    int speed;
    int gear;

public:
    void setSpeed(int s);
    int getSpeed();
};

#endif
