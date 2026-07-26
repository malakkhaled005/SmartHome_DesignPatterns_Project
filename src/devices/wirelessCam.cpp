#include <iostream>
#include "devices/wirelessCam.h"

wirelessCam::wirelessCam(const std::string& devicename) : securityCam(devicename){
    this->isConnectedToWiFi = false;
    this->batteryLevel = 100; 
    this->isCharging = false;
   
}

int wirelessCam::getBatteryLevel() {
    return batteryLevel;
}

void wirelessCam::connectToWiFi(const std::string& password) {
    //there should be a real password check here, but i didn't know to verify it based on what
    if(isConnectedToWiFi) {
        std::cout << name << " is already connected to WiFi." << std::endl;
    } else {
        isConnectedToWiFi = true;
        std::cout << name << " connected to WiFi." << std::endl;
    }
}

void wirelessCam::disconnectFromWiFi() {
    if (isConnectedToWiFi) {
        isConnectedToWiFi = false;
        std::cout << name << " disconnected from WiFi." << std::endl;
    } else {
        std::cout << name << " is not connected to WiFi." << std::endl;
    }
}

void wirelessCam::startCharging() {
    if (!isCharging) {
        isCharging = true;
        std::cout << name << " started charging." << std::endl;
    } else {
        std::cout << name << " is already charging." << std::endl;
    }
}

void wirelessCam::stopCharging() {
    if (isCharging) {
        isCharging = false;
        std::cout << name << " stopped charging." << std::endl;
    } else {
        std::cout << name << " is not charging." << std::endl;
    }
}

void wirelessCam::tickBattery() {
    if (status=="On" && !isCharging) {
        if (batteryLevel > 0) {
            batteryLevel = std::max(0, batteryLevel - 1);
            if (batteryLevel == 0) {
                std::cout << name << " battery empty, shutting down.\n";
                turnOff();
            } else if (batteryLevel <= 20) {
                std::cout << name << " battery low (" << batteryLevel << "%). Please charge.\n";
            }
        }
    }

    if (isCharging) {
        if (batteryLevel < 100) {
            batteryLevel = std::min(100, batteryLevel + 2);
            if (batteryLevel >= 100) {
                batteryLevel = 100;
                std::cout << name << " fully charged.\n";
                stopCharging();
            }
        }
    }
}

bool wirelessCam::isChargingStatus() {
    return isCharging;
}



