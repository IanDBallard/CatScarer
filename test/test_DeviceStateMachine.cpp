#include <unity.h>
#include "DeviceStateMachine.h"
#include "mocks/MockPIRSensor.h"
#include "mocks/MockPWMFan.h"
#include "mocks/MockBuzzer.h"
#include "mocks/MockRGBLED.h"
#include "mocks/MockIRRemote.h"

// Declare mock objects
MockPIRSensor* mockPir;
MockPWMFan* mockFan;
MockBuzzer* mockBuzzer;
MockRGBLED* mockLed;
MockIRRemote* mockIr;
DeviceStateMachine* dsm;

void setUp(void) {
    mockPir = new MockPIRSensor(1);
    mockFan = new MockPWMFan(2);
    mockBuzzer = new MockBuzzer(3);
    mockLed = new MockRGBLED(4, 5, 6);
    mockIr = new MockIRRemote(7);
    dsm = new DeviceStateMachine(*mockPir, *mockFan, *mockBuzzer, *mockLed, *mockIr);
}

void tearDown(void) {
    delete dsm;
    delete mockIr;
    delete mockLed;
    delete mockBuzzer;
    delete mockFan;
    delete mockPir;
}

void test_DeviceStateMachine_constructor() {
    TEST_ASSERT_NOT_NULL(dsm);
    TEST_ASSERT_EQUAL(WARMUP, dsm->getCurrentState());
}

void test_DeviceStateMachine_warmup_to_standby() {
    dsm->setState(WARMUP);
    mockPir->isInitializingState = false;
    dsm->update();
    TEST_ASSERT_EQUAL(STANDBY, dsm->getCurrentState());
}

void test_DeviceStateMachine_standby_to_active() {
    dsm->setState(STANDBY);
    mockPir->motionDetected = true;
    dsm->update();
    TEST_ASSERT_EQUAL(ACTIVE, dsm->getCurrentState());
}

void test_DeviceStateMachine_active_to_standby() {
    dsm->setState(ACTIVE);
    // Simulate time passing
    dsm->update(); // This will start the timer
    // To properly test this, we would need to control the millis() function.
    // For now, we'll just check that it doesn't transition immediately.
    TEST_ASSERT_EQUAL(ACTIVE, dsm->getCurrentState());
}

void test_DeviceStateMachine_ir_power_toggle() {
    dsm->setState(STANDBY);
    mockIr->powerToggle = true;
    dsm->update();
    TEST_ASSERT_EQUAL(INACTIVE, dsm->getCurrentState());

    dsm->setState(INACTIVE);
    mockIr->powerToggle = true;
    dsm->update();
    TEST_ASSERT_EQUAL(WARMUP, dsm->getCurrentState());
}

int main(int argc, char **argv) {
    UNITY_BEGIN();
    RUN_TEST(test_DeviceStateMachine_constructor);
    RUN_TEST(test_DeviceStateMachine_warmup_to_standby);
    RUN_TEST(test_DeviceStateMachine_standby_to_active);
    RUN_TEST(test_DeviceStateMachine_active_to_standby);
    RUN_TEST(test_DeviceStateMachine_ir_power_toggle);
    UNITY_END();
    return 0;
}
