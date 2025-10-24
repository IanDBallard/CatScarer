#ifndef MOCK_PWM_FAN_H
#define MOCK_PWM_FAN_H

#include "PWMFan.h"

class MockPWMFan : public PWMFan {
public:
    MockPWMFan(int pin) : PWMFan(pin) {}

    void begin() override { begin_called = true; }
    void turnOn(int speed = 255) override {
        on = true;
        this->speed = speed;
    }
    void turnOff() override { on = false; }
    void setSpeed(int speed) override { this->speed = speed; }

    // Test helpers
    bool isOn() { return on; }
    int getSpeed() { return speed; }

    bool begin_called = false;
    bool on = false;
    int speed = 0;
};

#endif // MOCK_PWM_FAN_H