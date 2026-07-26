#include   "devices/humidityThermostat.h"
#include <iostream>
HumidityThermostat::HumidityThermostat(const std::string& deviceName) : Thermostat(deviceName) {}

void HumidityThermostat::setCurrentHumidity(float humidity) {
    currentHumidity = humidity;
}

void HumidityThermostat::setTargetHumidity(float humidity) {
    targetHumidity = humidity;
}

float HumidityThermostat::getCurrentHumidity() {
    return currentHumidity;
}

float HumidityThermostat::getTargetHumidity() {
    return targetHumidity;
}

std::string HumidityThermostat::getStatus() const {
    return Thermostat::getStatus() + " | Current Humidity: " + std::to_string(currentHumidity) + "% | Target Humidity: " + std::to_string(targetHumidity) + "%";
}

