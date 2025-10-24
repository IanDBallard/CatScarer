#include <unity.h>
#include "mocks/MockArduino.h"
#include "Buzzer.h"

Buzzer* buzzer;

void setUp(void) {
    reset_mocks();
    buzzer = new Buzzer(1);
}

void tearDown(void) {
    delete buzzer;
}

void test_Buzzer_constructor() {
    TEST_ASSERT_EQUAL(1, buzzer->getPin());
}

void test_Buzzer_begin() {
    buzzer->begin();
    TEST_ASSERT_EQUAL(OUTPUT, pin_modes[1]);
}

void test_Buzzer_turnOn_turnOff() {
    buzzer->turnOn();
    TEST_ASSERT_EQUAL(1, tone_pin);
    TEST_ASSERT_EQUAL(1000, tone_frequency); // Default frequency
    buzzer->turnOff();
    TEST_ASSERT_EQUAL(0, tone_frequency);
}

void test_Buzzer_siren() {
    buzzer->startSiren();
    TEST_ASSERT_TRUE(buzzer->isSirenActive());
    buzzer->stopSiren();
    TEST_ASSERT_FALSE(buzzer->isSirenActive());
}

void test_Buzzer_siren_update() {
    buzzer->startSiren();
    buzzer->update();
    TEST_ASSERT_EQUAL(1, tone_pin);
    TEST_ASSERT_EQUAL(800, tone_frequency);

    advance_mock_millis(300);
    buzzer->update();
    TEST_ASSERT_EQUAL(400, tone_frequency);
}

int main(int argc, char **argv) {
    UNITY_BEGIN();
    RUN_TEST(test_Buzzer_constructor);
    RUN_TEST(test_Buzzer_begin);
    RUN_TEST(test_Buzzer_turnOn_turnOff);
    RUN_TEST(test_Buzzer_siren);
    RUN_TEST(test_Buzzer_siren_update);
    UNITY_END();
    return 0;
}
