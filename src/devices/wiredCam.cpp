#include <iostream>
#include "devices/wiredCam.h"

wiredCam::wiredCam(const std::string& devicename, const std::string& cableType, float cableLength, int volts)
    : securityCam(devicename) {
    this->cableType = cableType;
    this->cableLength = cableLength;
    this->volts = volts;
    this->isCableConnected = false; 
}

void wiredCam::turnOn() {
    if (!isCableConnected) {
        isCableConnected = true;
        status = "On";
        std::cout << name << " is now ON." << std::endl;
    } else {
        std::cout << name << " is already ON." << std::endl;
    }
}

void wiredCam::turnOff() {
    if (isCableConnected) {
        isCableConnected = false;
        status = "Off";
        std::cout << name << " is now OFF." << std::endl;
    } else {
        std::cout << name << " is already OFF." << std::endl;
    }
}

std::string wiredCam::displaywiredCamInfo() const {
    return "Device Name: " + name + "\nCable Type: " + cableType 
    + "\nCable Length: " + std::to_string(cableLength) + " meters\nVoltage: " + std::to_string(volts) + " volts\nCable Connected: "
     + (isCableConnected ? "Yes" : "No") + "\nRecording Status: " + (isRecording ? "Recording" : "Not Recording");
}