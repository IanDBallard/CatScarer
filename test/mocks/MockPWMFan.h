#ifndef MOCK_PWM_FAN_H
#define MOCK_PWM_FAN_H

#include "PWMFan.h"

class MockPWMFan : public PWMFan {
public:
    MockPWMFan(int pin) : PWMFan(pin) {}

    // Mock state
    bool isOn = false;
    int speed = 0;

    // Mock methods
    virtual void turnOn(int newSpeed = 255) {
        isOn = true;
        speed = newSpeed;
    }

    virtual void turnOff() {
        isOn = false;
        speed = 0;
    }

    virtual void setSpeed(int newSpeed) {
        speed = newSpeed;
    }
};

#endif // MOCK_PWM_FAN_H