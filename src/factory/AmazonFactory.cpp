#include "factory/AmazonFactory.h"

#include "devices/LEDs.h"
#include "devices/Hallogen.h"
#include "devices/ecoThermostat.h"
#include "devices/humidityThermostat.h"
#include "devices/wiredCam.h"
#include "devices/wirelessCam.h"
#include "devices/smartDoorLock.h"
#include "devices/MotionSensor.h"

Light* AmazonFactory::createLED(const std::string& name) {
    return new LEDs("Amazon " + name);
}

Light* AmazonFactory::createHallogen(const std::string& name) {
    return new Hallogen("Amazon " + name, 60, 10); 
}

Thermostat* AmazonFactory::createEcoThermostat(const std::string& name) {
    return new ecoThermostat("Amazon " + name);
}

Thermostat* AmazonFactory::createHumidityThermostat(const std::string& name) {
    return new HumidityThermostat("Amazon " + name);
}

securityCam* AmazonFactory::createWiredCam(const std::string& name) {
    return new wiredCam("Amazon " + name, "Ethernet", 100.50, 220);
}

securityCam* AmazonFactory::createWirelessCam(const std::string& name) {
    return new wirelessCam("Amazon " + name);
}

SmartDoorLock* AmazonFactory::createDoorLock(const std::string& name) {
    return new SmartDoorLock("Amazon " + name);
}

MotionSensor* AmazonFactory::createMotionSensor(const std::string& name) {
    return new MotionSensor("Amazon " + name);
}