#include "Arduino.h"
#include <iostream>

// Mock time
unsigned long current_time = 0;
unsigned long millis() {
    return current_time;
}

// Mock tone functions
void tone(uint8_t pin, unsigned int frequency, unsigned long duration) {}
void noTone(uint8_t pin) {}

// Mock pin functions
void pinMode(uint8_t pin, uint8_t mode) {}
int digitalRead(uint8_t pin) { return LOW; }
void digitalWrite(uint8_t pin, uint8_t val) {}
void analogWrite(uint8_t pin, int val) {}
long constrain(long x, long a, long b) {
    if (x < a) return a;
    if (x > b) return b;
    return x;
}

// Mock Serial implementation
void MockSerial::begin(long speed) {}
void MockSerial::print(const char* msg) { std::cout << msg; }
void MockSerial::println(const char* msg) { std::cout << msg << std::endl; }
void MockSerial::println(const String& s) { std::cout << s.c_str() << std::endl; }
int MockSerial::available() { return 0; }
char MockSerial::read() { return -1; }

MockSerial Serial;
