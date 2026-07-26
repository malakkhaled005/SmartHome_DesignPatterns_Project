#include "devices/MotionSensor.h"
#include <iostream>
#include <algorithm>

MotionSensor::MotionSensor(const std::string& deviceName) : SH_device(deviceName), sensitivity(5), motionDetected(false), isNight(false) {}

void MotionSensor::detectMotion(bool night) {
    isNight = night;
    // Simulate motion detection based on sensitivity and night conditions
    motionDetected = (rand() % 10) < sensitivity; 
    if (motionDetected) {
        notify(); 
    }
}

bool MotionSensor::getIsNight() const {
    return isNight;
}

bool MotionSensor::isMotionDetected() const {
    return motionDetected;
}

void MotionSensor::attach(Iobserver* observer) {
    observers.push_back(observer);
}

void MotionSensor::detach(Iobserver* observer) {
    observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
}

void MotionSensor::notify() {
    for (auto observer : observers) {
        observer->update(this);
    }
}

void MotionSensor::setSensitivity(int level) {
    if (level >= 1 && level <= 10) {
        sensitivity = level;
    }
    else {
        std::cout << "Sensitivity level must be between 1 and 10." << std::endl;
    }
}

int MotionSensor::getSensitivity(){
    return sensitivity;
}

std::string MotionSensor::getStatus() const {
    return name + " is " + (On ? "ON" : "OFF") + ", Sensitivity: " + std::to_string(sensitivity) + ", Motion Detected: " + (motionDetected ? "Yes" : "No") + ", Night: " + (isNight ? "Yes" : "No");
}

