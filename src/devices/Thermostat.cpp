#include "devices/Thermostat.h"
#include <iostream>

Thermostat::Thermostat(const std::string& deviceName) : SH_device(deviceName) {}

void Thermostat::setCurrentTemp(float temp) {
    currentTemp = temp;
}

void Thermostat::setTargetTemp(float temp) {
    targetTemp = temp;
}

void Thermostat::setMode(const std::string& newMode) {
    if (newMode == "Heating" || newMode == "Cooling") {
        mode = newMode;
    } else {
        std::cerr << "Invalid mode. Use 'Heating' or 'Cooling'.\n";
    }
}

float Thermostat::getCurrentTemp() {
    return currentTemp;
}

float Thermostat::getTargetTemp() {
    return targetTemp;
}
std::string Thermostat::getStatus() const {
    return name + " is " + status + " | Mode: " + mode + " | Current Temp: " + std::to_string(currentTemp) + "°C | Target Temp: " + std::to_string(targetTemp) + "°C";
}
