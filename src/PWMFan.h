#ifndef PWM_FAN_H
#define PWM_FAN_H

#ifdef PIO_UNIT_TESTING
#include "mocks/MockArduino.h"
#else
#include <Arduino.h>
#endif

class PWMFan {
public:
    // Constructor: Initializes the fan with the given PWM pin.
    PWMFan(int pwmPin);

    // Initializes the fan pin as an output.
    virtual void begin();

    // Turns the fan on with a specified speed (0-255 for analogWrite).
    virtual void turnOn(int speed = 255); // Default to full speed if no speed is given.

    // Turns the fan off.
    virtual void turnOff();

    // Sets the fan speed.
    virtual void setSpeed(int speed);

private:
    int _pwmPin;      // Private member to store the PWM pin connected to the fan.
    int _currentSpeed; // Store the current speed for reference.
};

#endif // PWM_FAN_H
