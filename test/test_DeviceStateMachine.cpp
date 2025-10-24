#include <unity.h>
#include "mocks/MockArduino.h"
#include "mocks/MockPIRSensor.h"
#include "mocks/MockPWMFan.h"
#include "mocks/MockBuzzer.h"
#include "mocks/MockRGBLED.h"
#include "mocks/MockIRRemote.h"
#include "DeviceStateMachine.h"

// Mocks
MockPIRSensor* pir;
MockPWMFan* fan;
MockBuzzer* buzzer;
MockRGBLED* led;
MockIRRemote* ir;

// State Machine
DeviceStateMachine* sm;

void setUp(void) {
    reset_mocks();
    pir = new MockPIRSensor(1);
    fan = new MockPWMFan(2);
    buzzer = new MockBuzzer(3);
    led = new MockRGBLED(4, 5, 6);
    ir = new MockIRRemote(7);
    sm = new DeviceStateMachine(reinterpret_cast<PIRSensor&>(*pir), reinterpret_cast<PWMFan&>(*fan), reinterpret_cast<Buzzer&>(*buzzer), reinterpret_cast<RGBLED&>(*led), reinterpret_cast<IRRemote&>(*ir));
}

void tearDown(void) {
    delete pir;
    delete fan;
    delete buzzer;
    delete led;
    delete ir;
    delete sm;
}

void test_DeviceStateMachine_constructor() {
    TEST_ASSERT_EQUAL(WARMUP, sm->getCurrentState());
}

void test_DeviceStateMachine_warmup_to_standby() {
    pir->setInitializing(false); // PIR warmup is complete
    sm->update();
    TEST_ASSERT_EQUAL(STANDBY, sm->getCurrentState());
}

void test_DeviceStateMachine_standby_to_active() {
    sm->setState(STANDBY);
    pir->setMotionDetected(true);
    sm->update();
    TEST_ASSERT_EQUAL(ACTIVE, sm->getCurrentState());
    TEST_ASSERT_TRUE(fan->isOn());
    TEST_ASSERT_TRUE(buzzer->isSirenActive());
}

void test_DeviceStateMachine_active_to_standby() {
    sm->setState(ACTIVE);
    advance_mock_millis(5001); // Default duration is 5000ms
    sm->update();
    TEST_ASSERT_EQUAL(STANDBY, sm->getCurrentState());
    TEST_ASSERT_FALSE(fan->isOn());
    TEST_ASSERT_FALSE(buzzer->isSirenActive());
}

void test_DeviceStateMachine_power_toggle_to_inactive() {
    sm->setState(STANDBY);
    ir->simulatePowerToggle();
    sm->update();
    TEST_ASSERT_EQUAL(INACTIVE, sm->getCurrentState());
}

void test_DeviceStateMachine_power_toggle_to_standby() {
    sm->setState(INACTIVE);
    ir->simulatePowerToggle();
    sm->update();
    TEST_ASSERT_EQUAL(STANDBY, sm->getCurrentState());
}

void test_DeviceStateMachine_inactive_ignores_motion() {
    sm->setState(INACTIVE);
    pir->setMotionDetected(true);
    sm->update();
    TEST_ASSERT_EQUAL(INACTIVE, sm->getCurrentState());
}

int main(int argc, char **argv) {
    UNITY_BEGIN();
    RUN_TEST(test_DeviceStateMachine_constructor);
    RUN_TEST(test_DeviceStateMachine_warmup_to_standby);
    RUN_TEST(test_DeviceStateMachine_standby_to_active);
    RUN_TEST(test_DeviceStateMachine_active_to_standby);
    RUN_TEST(test_DeviceStateMachine_power_toggle_to_inactive);
    RUN_TEST(test_DeviceStateMachine_power_toggle_to_standby);
    RUN_TEST(test_DeviceStateMachine_inactive_ignores_motion);
    UNITY_END();
    return 0;
}
