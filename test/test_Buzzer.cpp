#include <unity.h>
#include "mocks/MockBuzzer.h"

MockBuzzer* buzzer;

void setUp(void) {
    buzzer = new MockBuzzer(1);
}

void tearDown(void) {
    delete buzzer;
}

void test_Buzzer_constructor() {
    TEST_ASSERT_NOT_NULL(buzzer);
}

void test_Buzzer_turnOn() {
    buzzer->turnOn();
    TEST_ASSERT_TRUE(buzzer->isOn);
}

void test_Buzzer_turnOff() {
    buzzer->turnOff();
    TEST_ASSERT_FALSE(buzzer->isOn);
}

void test_Buzzer_startSiren() {
    buzzer->startSiren();
    TEST_ASSERT_TRUE(buzzer->sirenActive);
}

void test_Buzzer_stopSiren() {
    buzzer->stopSiren();
    TEST_ASSERT_FALSE(buzzer->sirenActive);
}

int main(int argc, char **argv) {
    UNITY_BEGIN();
    RUN_TEST(test_Buzzer_constructor);
    RUN_TEST(test_Buzzer_turnOn);
    RUN_TEST(test_Buzzer_turnOff);
    RUN_TEST(test_Buzzer_startSiren);
    RUN_TEST(test_Buzzer_stopSiren);
    UNITY_END();
    return 0;
}
