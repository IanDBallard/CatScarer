#include <unity.h>
#include "mocks/MockArduino.h"
#include "IRRemote.h"

IRRemote* remote;

void setUp(void) {
    reset_mocks();
    remote = new IRRemote(1);
    advance_mock_millis(200);
}

void tearDown(void) {
    delete remote;
}

void test_IRRemote_constructor() {
    TEST_ASSERT_EQUAL(1, remote->getPin());
}

void test_IRRemote_begin() {
    remote->begin();
}

void test_IRRemote_power_toggle() {
    remote->simulatePowerToggle();
    TEST_ASSERT_TRUE(remote->isPowerTogglePressed());
    remote->clearPowerToggle();
    TEST_ASSERT_FALSE(remote->isPowerTogglePressed());
}

void test_IRRemote_check_power_toggle() {
    remote->simulatePowerToggle();
    TEST_ASSERT_TRUE(remote->checkPowerToggle());
    TEST_ASSERT_FALSE(remote->isPowerTogglePressed());
}

void test_IRRemote_debouncing() {
    remote->simulatePowerToggle();
    TEST_ASSERT_TRUE(remote->checkPowerToggle());

    remote->simulatePowerToggle();
    TEST_ASSERT_FALSE(remote->checkPowerToggle());

    advance_mock_millis(200);
    remote->simulatePowerToggle();
    TEST_ASSERT_TRUE(remote->checkPowerToggle());
}

int main(int argc, char **argv) {
    UNITY_BEGIN();
    RUN_TEST(test_IRRemote_constructor);
    RUN_TEST(test_IRRemote_begin);
    RUN_TEST(test_IRRemote_power_toggle);
    RUN_TEST(test_IRRemote_check_power_toggle);
    RUN_TEST(test_IRRemote_debouncing);
    UNITY_END();
    return 0;
}
