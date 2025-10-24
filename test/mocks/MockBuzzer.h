#ifndef MOCK_BUZZER_H
#define MOCK_BUZZER_H

#include "Buzzer.h"

class MockBuzzer : public Buzzer {
public:
    MockBuzzer(int pin) : Buzzer(pin) {}

    void begin() override { begin_called = true; }
    void turnOn() override { on = true; }
    void turnOff() override { on = false; }
    void startSiren() override { siren_active = true; }
    void stopSiren() override { siren_active = false; }
    void update() override { update_called = true; }
    bool isSirenActive() const override { return siren_active; }

    // Test helpers
    bool isOn() { return on; }

    bool begin_called = false;
    bool update_called = false;
    bool on = false;
    bool siren_active = false;
};

#endif // MOCK_BUZZER_H