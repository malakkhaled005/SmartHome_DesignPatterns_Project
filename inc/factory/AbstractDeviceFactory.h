#ifndef ABSTRACTDEVICEFACTORY_H
#define ABSTRACTDEVICEFACTORY_H

#include "../devices/Light.h"
#include "../devices/Thermostat.h"
#include "../devices/securityCam.h"
#include "../devices/smartDoorLock.h"
#include "../devices/MotionSensor.h"

class AbstractDeviceFactory {
public:
    virtual Light* createLED(const std::string& name) = 0;
    virtual Light* createHallogen(const std::string& name) = 0;

    virtual Thermostat* createEcoThermostat(const std::string& name) = 0;
    virtual Thermostat* createHumidityThermostat(const std::string& name) = 0;

    virtual securityCam* createWiredCam(const std::string& name) = 0;
    virtual securityCam* createWirelessCam(const std::string& name) = 0;

    virtual SmartDoorLock* createDoorLock(const std::string& name) = 0;
    virtual MotionSensor* createMotionSensor(const std::string& name) = 0;

    virtual ~AbstractDeviceFactory() = default;
};

#endif