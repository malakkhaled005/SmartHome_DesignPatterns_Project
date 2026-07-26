#include "devices/smartDoorLock.h"
#include <iostream>
#include <algorithm>

SmartDoorLock::SmartDoorLock(const std::string& deviceName) : SH_device(deviceName), Locked(true), armed(true) {}

void SmartDoorLock::lock() {
    Locked = true;
}

void SmartDoorLock::unlock() {
    Locked = false;
    notify();
}

bool SmartDoorLock::IsLocked() const {
    return Locked;
}

bool SmartDoorLock::IsArmed() const {
    return armed;
}

void SmartDoorLock::attach(Iobserver* observer) {
    observers.push_back(observer);
}

void SmartDoorLock::detach(Iobserver* observer) {
    observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
}

void SmartDoorLock::notify() {
    for (auto observer : observers) {
        observer->update(this);
    }
}

std::string SmartDoorLock::getStatus() const {
    return name + " is " + (Locked ? "LOCKED" : "UNLOCKED") + ", Armed: " + (armed ? "Yes" : "No");
}

void SmartDoorLock::arm()   { armed = true;  std::cout << name << " armed.\n"; }
void SmartDoorLock::disarm(){ armed = false; std::cout << name << " disarmed.\n"; }
