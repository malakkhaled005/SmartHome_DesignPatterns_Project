#include "factory/AppleFactory.h"

#include "devices/LEDs.h"
#include "devices/Hallogen.h"
#include "devices/ecoThermostat.h"
#include "devices/humidityThermostat.h"
#include "devices/wiredCam.h"
#include "devices/wirelessCam.h"
#include "devices/smartDoorLock.h"
#include "devices/MotionSensor.h"

Light* AppleFactory::createLED(const std::string& name) {
    return new LEDs("Apple " + name);
}

Light* AppleFactory::createHallogen(const std::string& name) {
    return new Hallogen("Apple " + name, 120, 15); 
}

Thermostat* AppleFactory::createEcoThermostat(const std::string& name) {
    return new ecoThermostat("Apple " + name);
}

Thermostat* AppleFactory::createHumidityThermostat(const std::string& name) {
    return new HumidityThermostat("Apple " + name);
}

securityCam* AppleFactory::createWiredCam(const std::string& name) {
    return new wiredCam("Apple " + name, "Ethernet", 75.0, 180);   // parameters for cable type, length, and voltage different specs than Amazon version
}

securityCam* AppleFactory::createWirelessCam(const std::string& name) {
    return new wirelessCam("Apple " + name);
}

SmartDoorLock* AppleFactory::createDoorLock(const std::string& name) {
    return new SmartDoorLock("Apple " + name);
}

MotionSensor* AppleFactory::createMotionSensor(const std::string& name) {
    return new MotionSensor("Apple " + name);
}