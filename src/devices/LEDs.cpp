#include <iostream>
#include "devices/LEDs.h"
using namespace std;

LEDs::LEDs(const string& Lname):Light(Lname) {
    this->RGB = false;
    this->dynamicEffects = false;
}

void LEDs::enableRGB() {
    this->RGB = true;
    cout << name << ": RGB mode enabled." << endl;
}

void LEDs::setRGBColor(int r, int g, int b) {
    if (RGB) {
        cout << name << ": RGB color set to (" << r << ", " << g << ", " << b << ")." << endl;
    } else {
        cout << name << ": RGB mode is not enabled. Please enable RGB mode first." << endl;
    }
}

void LEDs::enableDynamicEffects() {
    this->dynamicEffects = true;
    cout << name << ": Dynamic effects enabled." << endl;
}

string LEDs::getStatus() const {
    string status = name + " is " + (this->status == "On" ? "On" : "Off") + ", Brightness: " + to_string(brightnessLevel);
    if (RGB) {
        status += ", RGB mode enabled";
    } else {
        status += ", RGB mode disabled";
    }
    if (dynamicEffects) {
        status += ", Dynamic effects enabled";
    } else {
        status += ", Dynamic effects disabled";
    }
    return status;
}