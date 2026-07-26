#include <iostream>
#include "devices/Light.h"
#include "devices/MotionSensor.h"
using namespace std;

Light::Light( const string& Lname):SH_device(Lname) {
    this->brightnessLevel = 0;
}
//to force range of brightness (0-100)
void Light::setBrightness(int bl){
    if(bl < 0) {
        this->brightnessLevel = 0;
    } else if(bl > 100) {
        this->brightnessLevel = 100;
    } else {
        this->brightnessLevel = bl;
    }

    cout << name << " brightness set to " << brightnessLevel << endl;

}

int Light::getBrightness() {
    return this->brightnessLevel;
}

void Light::dimBy(int dimvalue) {
    setBrightness(this->brightnessLevel - dimvalue);
    status = "Dimmed";
    cout << name << " dimmed to " << brightnessLevel << endl;
}

void Light::increaseBrightness(int bl) {
    setBrightness(this->brightnessLevel + bl);
    cout << name << " brightness increased to " << brightnessLevel << endl;
}

void Light::turnOn() {
    SH_device::turnOn();
    setBrightness(50); // Default brightness when turned on
}

void Light::turnOff() {
    setBrightness(0);
    SH_device::turnOff();
     // Set brightness to 0 when turned off
}

void Light::update(ISubject* subject) {
    MotionSensor* motionSensor = dynamic_cast<MotionSensor*>(subject);
    if (motionSensor && motionSensor->isMotionDetected() && motionSensor->getIsNight()) {
        turnOn();
        cout << name << " turned ON due to motion detected at night." << endl;
    }
}
