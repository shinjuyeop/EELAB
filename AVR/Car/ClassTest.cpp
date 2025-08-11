#include <stdio.h>

class Car {
private:
    int speed;
    int gear;

public:
    void setSpeed(int s) {
        if (s < 0) {
            printf("Err: Invalid speed value \n");
            return;
        }
        speed = s;
    }

    int getSpeed() {
        return speed;
    }
};

int main() {
    Car myCar;
    myCar.setSpeed(100);
    printf("Speed: %d\n", myCar.getSpeed());

    myCar.setSpeed(-20);
    printf("Speed: %d\n", myCar.getSpeed());

    return 0;
}
