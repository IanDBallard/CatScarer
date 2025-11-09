#ifndef MOCK_BUZZER_H
#define MOCK_BUZZER_H

#include "Buzzer.h"

class MockBuzzer : public Buzzer {
public:
    MockBuzzer(int pin) : Buzzer(pin) {}

    // Mock state
    bool sirenActive = false;
    bool isOn = false;

    // Mock methods
    virtual void startSiren() { sirenActive = true; }
    virtual void stopSiren() { sirenActive = false; }
    virtual void turnOn() { isOn = true; }
    virtual void turnOff() { isOn = false; }
    virtual void update() {} // No-op
};

#endif // MOCK_BUZZER_H