#include "devices/ecoThermostat.h"
#include <iostream>

ecoThermostat::ecoThermostat(const std::string& deviceName) : Thermostat(deviceName), ecoMode(false) {}

void ecoThermostat::enableEcoMode() {
    ecoMode = true;
    ecoHeatingTemp = 18.5; // Example eco heating temp
    ecoCoolingTemp = 26.5; // Example eco cooling temp
    std::cout << "Eco mode enabled for " << name << ". Heating set to " << ecoHeatingTemp << "°C and Cooling set to " << ecoCoolingTemp << "°C.\n";
}

void ecoThermostat::disableEcoMode() {
    ecoMode = false;
    std::cout << "Eco mode disabled for " << name << ".\n";
}
std::string ecoThermostat::getStatus() const {
    std::string ecoStatus = ecoMode ? "Eco Mode: On" : "Eco Mode: Off";
    return Thermostat::getStatus() + " | " + ecoStatus;
}