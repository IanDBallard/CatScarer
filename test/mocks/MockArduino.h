#ifndef MOCK_ARDUINO_H
#define MOCK_ARDUINO_H

#include <cstdint>
#include <iostream>
#include <map>
#include <string>
#include <vector>

// Arduino constants
#define HIGH 1
#define LOW 0
#define INPUT 0
#define OUTPUT 1

// Mock time
inline unsigned long mock_millis_value = 0;
inline unsigned long millis() {
    return mock_millis_value;
}
inline void set_mock_millis(unsigned long value) {
    mock_millis_value = value;
}
inline void advance_mock_millis(unsigned long ms) {
    mock_millis_value += ms;
}

// Mock GPIO
inline std::map<int, int> pin_modes;
inline std::map<int, int> digital_writes;
inline std::map<int, int> analog_writes;
inline std::map<int, int> digital_reads;

inline void pinMode(int pin, int mode) {
    pin_modes[pin] = mode;
}

inline void digitalWrite(int pin, int value) {
    digital_writes[pin] = value;
}

inline void analogWrite(int pin, int value) {
    analog_writes[pin] = value;
}

inline int digitalRead(int pin) {
    if (digital_reads.count(pin)) {
        return digital_reads[pin];
    }
    return LOW; // Default to LOW
}

inline void set_digital_read(int pin, int value) {
    digital_reads[pin] = value;
}

// Mock tone
inline uint8_t tone_pin = 0;
inline unsigned int tone_frequency = 0;
inline unsigned long tone_duration = 0;

inline void tone(uint8_t pin, unsigned int frequency, unsigned long duration = 0) {
    tone_pin = pin;
    tone_frequency = frequency;
    tone_duration = duration;
}

inline void noTone(uint8_t pin) {
    tone_pin = pin; // to know which pin had noTone called.
    tone_frequency = 0;
    tone_duration = 0;
}

// Mock Serial
class MockSerial {
public:
    std::vector<std::string> printed_lines;
    std::string input_buffer;
    void begin(int baud);
    void print(const char* msg);
    void println(const char* msg);
    void println(int msg);
    void clear();
    int available();
    char read();
};

inline MockSerial Serial;

inline void MockSerial::begin(int baud) {}
inline void MockSerial::print(const char* msg) {
    // For simplicity, we'll just add to the printed lines
    printed_lines.push_back(msg);
}
inline void MockSerial::println(const char* msg) {
    printed_lines.push_back(msg);
}
inline void MockSerial::println(int msg) {
    printed_lines.push_back(std::to_string(msg));
}
inline void MockSerial::clear() {
    printed_lines.clear();
}
inline int MockSerial::available() {
    return input_buffer.length();
}
inline char MockSerial::read() {
    if (input_buffer.length() > 0) {
        char c = input_buffer[0];
        input_buffer.erase(0, 1);
        return c;
    }
    return -1;
}

// Mock constrain
inline long constrain(long x, long a, long b) {
    if (x < a) return a;
    if (x > b) return b;
    return x;
}

// Mock delay
inline void delay(unsigned long ms) {
    advance_mock_millis(ms);
}

// Mock String
class String {
public:
    String(const char* c);
    String(int i);
    const char* c_str();
    String operator+(const String& other);
private:
    std::string s;
};

inline String::String(const char* c) : s(c) {}
inline String::String(int i) : s(std::to_string(i)) {}
inline const char* String::c_str() { return s.c_str(); }
inline String String::operator+(const String& other) {
    return String((s + other.s).c_str());
}


// Helper to reset all mocks
inline void reset_mocks() {
    mock_millis_value = 0;
    pin_modes.clear();
    digital_writes.clear();
    analog_writes.clear();
    digital_reads.clear();
    tone_pin = 0;
    tone_frequency = 0;
    tone_duration = 0;
    Serial.clear();
}

#endif // MOCK_ARDUINO_H