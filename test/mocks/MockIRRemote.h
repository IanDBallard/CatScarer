#ifndef MOCK_IR_REMOTE_H
#define MOCK_IR_REMOTE_H

#include "IRRemote.h"

class MockIRRemote : public IRRemote {
public:
    MockIRRemote(int pin) : IRRemote(pin) {}

    // Mock state
    bool powerToggle = false;

    // Mock methods
    virtual void update() {} // No-op
    virtual bool isPowerTogglePressed() { return powerToggle; }
    virtual void clearPowerToggle() { powerToggle = false; }
    virtual bool checkPowerToggle() {
        bool val = powerToggle;
        powerToggle = false;
        return val;
    }
};

#endif // MOCK_IR_REMOTE_H