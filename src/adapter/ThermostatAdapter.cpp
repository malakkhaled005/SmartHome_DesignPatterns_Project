#include "adapter/ThermostatAdapter.h"

ThermostatAdapter::ThermostatAdapter(ExternalThermostat* device, const std::string& name)
    : externalDevice(device), name(name) {}

void ThermostatAdapter::turnOn() {
    externalDevice->powerOn();
}

void ThermostatAdapter::turnOff() {
    externalDevice->powerOff();
}

std::string ThermostatAdapter::getStatus() const {
    return name + ": " + externalDevice->getexternalStatus();
}

void ThermostatAdapter::setTemperature(double temp) {
    externalDevice->adjustTemperature(temp);
}