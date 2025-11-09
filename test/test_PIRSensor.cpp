#include <unity.h>
#include "mocks/MockPIRSensor.h"

MockPIRSensor* sensor;

void setUp(void) {
    sensor = new MockPIRSensor(1);
}

void tearDown(void) {
    delete sensor;
}

void test_PIRSensor_constructor() {
    TEST_ASSERT_NOT_NULL(sensor);
}

void test_PIRSensor_begin() {
    sensor->begin();
    // No assertion, just checking for crashes
}

void test_PIRSensor_warmup_period() {
    sensor->isInitializingState = true;
    TEST_ASSERT_TRUE(sensor->isInitializing());
    sensor->isInitializingState = false;
    TEST_ASSERT_FALSE(sensor->isInitializing());
}

void test_PIRSensor_motion_detection() {
    sensor->motionDetected = true;
    TEST_ASSERT_TRUE(sensor->isMotionDetected());
    sensor->motionDetected = false;
    TEST_ASSERT_FALSE(sensor->isMotionDetected());
}

int main(int argc, char **argv) {
    UNITY_BEGIN();
    RUN_TEST(test_PIRSensor_constructor);
    RUN_TEST(test_PIRSensor_begin);
    RUN_TEST(test_PIRSensor_warmup_period);
    RUN_TEST(test_PIRSensor_motion_detection);
    UNITY_END();
    return 0;
}
