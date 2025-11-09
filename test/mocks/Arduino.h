#ifndef MOCK_ARDUINO_H
#define MOCK_ARDUINO_H

#include <cstdint>
#include <string>
#include <iostream>

// Mock Arduino types
#define HIGH 0x1
#define LOW  0x0
#define INPUT 0x0
#define OUTPUT 0x1
#define INPUT_PULLUP 0x2

// Mock Arduino functions
unsigned long millis();
void tone(uint8_t pin, unsigned int frequency, unsigned long duration = 0);
void noTone(uint8_t pin);
void pinMode(uint8_t pin, uint8_t mode);
int digitalRead(uint8_t pin);
void digitalWrite(uint8_t pin, uint8_t val);
void analogWrite(uint8_t pin, int val);
long constrain(long x, long a, long b);

// Mock String class
class String {
public:
    String(const char* cstr = "") : s(cstr) {}
    String(int val) : s(std::to_string(val)) {}
    String operator+(const String& other) const { return String((s + other.s).c_str()); }
    const char* c_str() const { return s.c_str(); }
private:
    std::string s;
};

inline String operator+(const char* cstr, const String& str) {
    return String(cstr) + str;
}

// Mock Serial object
class MockSerial {
public:
    void begin(long speed);
    void print(const char*);
    void println(const char*);
    void println(const String& s);
    int available();
    char read();
};

extern MockSerial Serial;

#endif // MOCK_ARDUINO_H