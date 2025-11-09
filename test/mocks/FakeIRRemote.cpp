#include "IRRemote.h"

// Dummy implementations for IRRemote class
IRRemote::IRRemote(int pin) {}
void IRRemote::begin() {}
void IRRemote::update() {}
bool IRRemote::isPowerTogglePressed() { return false; }
void IRRemote::clearPowerToggle() {}
bool IRRemote::checkPowerToggle() { return false; }
void IRRemote::simulatePowerToggle() {}
