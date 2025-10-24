#ifndef MOCK_IRREMOTE_H
#define MOCK_IRREMOTE_H

#include "IRRemote.h"

class MockIRRemote : public IRRemote {
public:
    MockIRRemote(int pin) : IRRemote(pin) {}

    void begin() override { begin_called = true; }
    void update() override { update_called = true; }
    bool isPowerTogglePressed() override { return power_toggle_pressed; }
    void clearPowerToggle() override { power_toggle_pressed = false; }
    bool checkPowerToggle() override {
        bool result = power_toggle_pressed;
        if (result) {
            power_toggle_pressed = false;
        }
        return result;
    }
    void simulatePowerToggle() override { power_toggle_pressed = true; }

    // Test helpers
    void setPowerTogglePressed(bool value) { power_toggle_pressed = value; }

    bool begin_called = false;
    bool update_called = false;
    bool power_toggle_pressed = false;
};

#endif // MOCK_IRREMOTE_H