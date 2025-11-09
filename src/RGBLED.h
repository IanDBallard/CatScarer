#ifndef RGB_LED_H
#define RGB_LED_H

#include <Arduino.h>

class RGBLED {
public:
    // Constructor: Initializes the RGB LED with the pins for Red, Green, and Blue.
    // Assumes a COMMON CATHODE RGB LED.
    RGBLED(int redPin, int greenPin, int bluePin);

    // Initializes the LED pins as outputs.
    virtual void begin();

    // Sets the color of the LED using RGB values (0-255 for each color).
    virtual void setColor(int r, int g, int b);

    // Convenience method to turn the LED off.
    virtual void turnOff();

private:
    int _redPin;
    int _greenPin;
    int _bluePin;
};

#endif // RGB_LED_H