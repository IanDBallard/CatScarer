#ifndef IRREMOTE_H
#define IRREMOTE_H

#ifdef PIO_UNIT_TESTING
#include "mocks/MockArduino.h"
#else
#include <Arduino.h>
#endif

class IRRemote {
private:
    int irPin;
    bool powerTogglePressed;
    unsigned long lastDebounceTime;
    static const unsigned long DEBOUNCE_DELAY = 200; // 200ms debounce
    
    // IR codes for Elegoo remote (adjust as needed)
    const unsigned int POWER_COMMAND = 0x45; // Example power button code
    
public:
    // Constructor
    IRRemote(int pin);
    
    // Initializes the IR receiver
    virtual void begin();
    
    // Updates the IR receiver state (should be called in main loop)
    virtual void update();
    
    // Checks if power toggle button was pressed
    virtual bool isPowerTogglePressed();
    
    // Clears the power toggle flag
    virtual void clearPowerToggle();
    
    // Checks and clears power toggle in one call (convenience method)
    virtual bool checkPowerToggle();
    
    // For testing - simulate power toggle via serial command
    virtual void simulatePowerToggle();

    // Test helper
    int getPin() { return irPin; }
};

#endif // IRREMOTE_H
