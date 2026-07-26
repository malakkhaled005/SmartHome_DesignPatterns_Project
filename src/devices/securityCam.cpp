#include <iostream>
#include "devices/securityCam.h"
#include "devices/smartDoorLock.h"
#include <iostream>

securityCam::securityCam(const std::string& devicename) : SH_device(devicename), isRecording(false) {}

void securityCam::startRecording() {
    if (!isRecording) {
        isRecording = true;
        std::cout << name << " started recording." << std::endl;
    }
}

void securityCam::stopRecording() {
    if (isRecording) {
        isRecording = false;
        std::cout << name << " stopped recording." << std::endl;
    }
}

void securityCam::update(ISubject* subject) {
    SmartDoorLock* doorLock = dynamic_cast<SmartDoorLock*>(subject);
    if (doorLock && !doorLock->IsLocked() && doorLock->IsArmed()) {
        std::cout << name << " Alert: Intrusion detected!" << std::endl;
        startRecording();
    }
}

std::string securityCam::getStatus() const {
    return name + " is " + (On ? "ON" : "OFF") + (isRecording ? " [RECORDING]" : " [NOT RECORDING]");
}