#ifndef AMAZONFACTORY_H
#define AMAZONFACTORY_H

#include "AbstractDeviceFactory.h"

class AmazonFactory : public AbstractDeviceFactory {
public:
    Light* createLED(const std::string& name) override;
    Light* createHallogen(const std::string& name) override;

    Thermostat* createEcoThermostat(const std::string& name) override;
    Thermostat* createHumidityThermostat(const std::string& name) override;

    securityCam* createWiredCam(const std::string& name) override;
    securityCam* createWirelessCam(const std::string& name) override;

    SmartDoorLock* createDoorLock(const std::string& name) override;
    MotionSensor* createMotionSensor(const std::string& name) override;
     ~AmazonFactory() = default;
};

#endif