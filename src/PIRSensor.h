#ifndef PIR_SENSOR_H
#define PIR_SENSOR_H

#ifdef PIO_UNIT_TESTING
#include "mocks/MockArduino.h"
#else
#include <Arduino.h>
#endif

class PIRSensor {
public:
    // Constructor: Initializes the PIR sensor with the given pin.
    PIRSensor(int pin);

    // Initializes the sensor pin as an input and starts warm-up timer.
    virtual void begin();

    // Updates the sensor state (should be called in main loop).
    virtual void update();

    // Checks if motion is currently detected.
    virtual bool isMotionDetected();
    
    // Returns true if sensor is still in warm-up period.
    virtual bool isInitializing();

    // Test helper
    int getPin() { return _pirPin; }

private:
    int _pirPin; // Private member to store the digital pin connected to the PIR sensor.
    unsigned long _warmUpStartTime; // When warm-up period started
    unsigned long _warmUpDuration; // How long warm-up should take (45 seconds)
    bool _isInitialized; // Whether warm-up is complete
};

#endif // PIR_SENSOR_H
