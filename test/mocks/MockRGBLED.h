#ifndef MOCK_RGB_LED_H
#define MOCK_RGB_LED_H

#include "RGBLED.h"

class MockRGBLED : public RGBLED {
public:
    MockRGBLED(int r, int g, int b) : RGBLED(r, g, b) {}

    void begin() override { begin_called = true; }
    void setColor(int r, int g, int b) override {
        this->r = r;
        this->g = g;
        this->b = b;
    }
    void turnOff() override {
        r = 0;
        g = 0;
        b = 0;
    }

    // Test helpers
    int getRed() { return r; }
    int getGreen() { return g; }
    int getBlue() { return b; }

    bool begin_called = false;
    int r = 0, g = 0, b = 0;
};

#endif // MOCK_RGB_LED_H