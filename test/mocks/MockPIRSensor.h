#ifndef MOCK_PIR_SENSOR_H
#define MOCK_PIR_SENSOR_H

#include "PIRSensor.h"

class MockPIRSensor : public PIRSensor {
public:
    MockPIRSensor(int pin) : PIRSensor(pin) {}

    void begin() override {
        begin_called = true;
    }

    void update() override {
        update_called = true;
    }

    bool isMotionDetected() override {
        return motion_detected;
    }

    bool isInitializing() override {
        return initializing;
    }

    // Test helpers
    void setMotionDetected(bool value) {
        motion_detected = value;
    }

    void setInitializing(bool value) {
        initializing = value;
    }

    bool begin_called = false;
    bool update_called = false;
    bool motion_detected = false;
    bool initializing = true;
};

#endif // MOCK_PIR_SENSOR_H