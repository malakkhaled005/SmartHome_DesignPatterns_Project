#include "adapter/externalThermostat.h"

ExternalThermostat::ExternalThermostat()
    : power(false), temp(20.0) {}

void ExternalThermostat::powerOn() {
    power = true;
}

void ExternalThermostat::powerOff() {
    power = false;
}

void ExternalThermostat::adjustTemperature(float newTemp) {
    temp = newTemp;
}

std::string ExternalThermostat::getexternalStatus() const {
    return power ? "External Thermostat ON" : "External Thermostat OFF";
}