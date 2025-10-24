#ifndef BUZZER_H
#define BUZZER_H

#ifdef PIO_UNIT_TESTING
#include "mocks/MockArduino.h"
#else
#include <Arduino.h>
#endif

class Buzzer {
public:
    // Constructor: Initializes the buzzer with the given pin.
    Buzzer(int pin);

    // Initializes the buzzer pin as an output.
    virtual void begin();

    // Turns the buzzer on with continuous tone.
    virtual void turnOn();

    // Turns the buzzer off.
    virtual void turnOff();

    // Starts siren mode (non-blocking).
    virtual void startSiren();

    // Stops siren mode.
    virtual void stopSiren();

    // Updates siren state - call this in main loop for non-blocking operation.
    virtual void update();

    // Returns true if siren is currently active.
    virtual bool isSirenActive() const;

    // Test helper
    int getPin() { return _buzzerPin; }

private:
    int _buzzerPin;           // Private member to store the digital pin connected to the buzzer.
    bool _sirenActive;        // Whether siren mode is active
    bool _currentTone;        // Current tone state (true = high freq, false = low freq)
    unsigned long _lastToneChange; // Last time the tone changed
    unsigned long _toneDuration;   // Duration of each tone in milliseconds
    int _highFreq;            // High frequency for siren (Hz)
    int _lowFreq;             // Low frequency for siren (Hz)
};

#endif // BUZZER_H
