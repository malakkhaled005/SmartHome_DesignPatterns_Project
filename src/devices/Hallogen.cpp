#include <iostream>
#include "devices/Hallogen.h"
using namespace std;

Hallogen::Hallogen(const string& name, const int watts, const int heatOutput):Light(name) {
    this->HLwatts = watts;
    this->heatOutput = heatOutput;
    this->colorTemp = 3000; // Default color temperature (warm white)
}

void Hallogen::setColorTemperature(int temperature) {
    if (temperature < 1000) {
        this->colorTemp = 1000;
    } else if (temperature > 10000) {
        this->colorTemp = 10000;
    } else {
        this->colorTemp = temperature;
    }
    cout << name << " color temperature set to " << colorTemp << "K" << endl;
}

string Hallogen::getColorTemperatureString() const {
    if (colorTemp < 3000) {
        return "Warm ";
    } else if (colorTemp < 5000) {
        return "warm White";
    } else if (colorTemp < 6500) {
        return "Daylight";
    } else {
        return "Cool White";
    }
}

int Hallogen::getWatts() {
    return this->HLwatts;
}

int Hallogen::getHeatOutput() {
    return this->heatOutput;
}

string Hallogen::getStatus() const {
    return name + " is " + (this->status == "On" ? "On" : "Off") + ", Brightness: " + to_string(brightnessLevel) +
     ", Color Temperature: " + getColorTemperatureString() + " (" + to_string(colorTemp) + "K), Watts: " + to_string(HLwatts) +
      ", Heat Output: " + to_string(heatOutput) + "Celsius";
}