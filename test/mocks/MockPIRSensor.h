#ifndef MOCK_PIR_SENSOR_H
#define MOCK_PIR_SENSOR_H

#include "PIRSensor.h"

class MockPIRSensor : public PIRSensor {
public:
    MockPIRSensor(int pin) : PIRSensor(pin) {}

    // Mock methods
    bool motionDetected = false;
    bool isInitializingState = false;

    virtual void update() {} // No-op
    virtual bool isMotionDetected() { return motionDetected; }
    virtual bool isInitializing() { return isInitializingState; }
};

#endif // MOCK_PIR_SENSOR_H