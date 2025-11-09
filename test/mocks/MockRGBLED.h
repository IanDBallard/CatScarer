#ifndef MOCK_RGB_LED_H
#define MOCK_RGB_LED_H

#include "RGBLED.h"

class MockRGBLED : public RGBLED {
public:
    MockRGBLED(int r, int g, int b) : RGBLED(r, g, b) {}

    // Mock state
    int red = 0, green = 0, blue = 0;

    // Mock methods
    virtual void setColor(int r, int g, int b) {
        red = r;
        green = g;
        blue = b;
    }

    virtual void turnOff() {
        red = 0;
        green = 0;
        blue = 0;
    }
};

#endif // MOCK_RGB_LED_H