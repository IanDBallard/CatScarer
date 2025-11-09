#include <unity.h>
#include "mocks/MockIRRemote.h"

MockIRRemote* remote;

void setUp(void) {
    remote = new MockIRRemote(1);
}

void tearDown(void) {
    delete remote;
}

void test_IRRemote_constructor() {
    TEST_ASSERT_NOT_NULL(remote);
}

void test_IRRemote_power_toggle() {
    remote->powerToggle = true;
    TEST_ASSERT_TRUE(remote->isPowerTogglePressed());
    TEST_ASSERT_TRUE(remote->checkPowerToggle());
    TEST_ASSERT_FALSE(remote->isPowerTogglePressed());
}

int main(int argc, char **argv) {
    UNITY_BEGIN();
    RUN_TEST(test_IRRemote_constructor);
    RUN_TEST(test_IRRemote_power_toggle);
    UNITY_END();
    return 0;
}
