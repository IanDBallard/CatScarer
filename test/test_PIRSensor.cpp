#include <unity.h>
#include "mocks/MockArduino.h"
#include "PIRSensor.h"

PIRSensor* sensor;

void setUp(void) {
    reset_mocks();
    sensor = new PIRSensor(1);
}

void tearDown(void) {
    delete sensor;
}

void test_PIRSensor_constructor() {
    TEST_ASSERT_EQUAL(1, sensor->getPin());
}

void test_PIRSensor_begin() {
    sensor->begin();
    TEST_ASSERT_EQUAL(INPUT, pin_modes[1]);
}

void test_PIRSensor_initialization() {
    sensor->begin();
    TEST_ASSERT_TRUE(sensor->isInitializing());
    set_mock_millis(45000);
    sensor->update();
    TEST_ASSERT_FALSE(sensor->isInitializing());
}

void test_PIRSensor_motion_detection() {
    sensor->begin();
    set_mock_millis(45000); // End initialization
    sensor->update();

    set_digital_read(1, HIGH);
    sensor->update();
    TEST_ASSERT_TRUE(sensor->isMotionDetected());

    set_digital_read(1, LOW);
    sensor->update();
    TEST_ASSERT_FALSE(sensor->isMotionDetected());
}

int main(int argc, char **argv) {
    UNITY_BEGIN();
    RUN_TEST(test_PIRSensor_constructor);
    RUN_TEST(test_PIRSensor_begin);
    RUN_TEST(test_PIRSensor_initialization);
    RUN_TEST(test_PIRSensor_motion_detection);
    UNITY_END();
    return 0;
}
