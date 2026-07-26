#ifndef SHFACADE_H
#define SHFACADE_H

#include "../factory/AbstractDeviceFactory.h"
#include "../factory/AmazonFactory.h"
#include "../factory/AppleFactory.h"
#include "../composite/Dgroup.h"
#include "../command/Invoker.h"
#include "../command/OnCommand.h"
#include "../command/OffCommand.h"
#include "../strategy/AutomationController.h"
#include "../strategy/energySavingMode.h"
#include "../strategy/comfortMode.h"
#include "../adapter/ThermostatAdapter.h"
#include "../adapter/externalThermostat.h"
#include "../devices/MotionSensor.h"
#include "../devices/smartDoorLock.h"
#include "../devices/securityCam.h"
#include "../devices/Light.h"

#include <vector>
#include <string>
#include <map>

// SHfacade (Facade Pattern)
// Provides a single simplified interface to the entire Smart Home system.
// Internally coordinates: AbstractFactory, Composite, Command, Strategy, Observer, Adapter.
class SHfacade {
private:
    AbstractDeviceFactory*  factory;
    Invoker                 invoker;
    AutomationController    controller;

    // Owned devices (raw pointers; facade manages lifetime)
    std::vector<D_component*>  allDevices;
    std::vector<Dgroup*>       allGroups;

    // Strategy instances (reused)
    energySavingMode  energyStrategy;
    ComfortMode       comfortStrategy;

    // Helper: find group by name
    Dgroup* findGroup(const std::string& groupName);

public:
    // ── Lifecycle ─────────────────────────────────────────────
    SHfacade();
    ~SHfacade();

    // ── Factory brand selection ────────────────────────────────
    void setBrand(const std::string& brand); // "Amazon" | "Apple"

    // ── Device creation (delegates to factory) ────────────────
    Light*         addLED           (const std::string& name, const std::string& groupName = "");
    Light*         addHallogen      (const std::string& name, const std::string& groupName = "");
    Thermostat*    addEcoThermostat (const std::string& name, const std::string& groupName = "");
    Thermostat*    addHumidityThermostat(const std::string& name, const std::string& groupName = "");
    securityCam*   addWiredCam      (const std::string& name, const std::string& groupName = "");
    securityCam*   addWirelessCam   (const std::string& name, const std::string& groupName = "");
    SmartDoorLock* addDoorLock      (const std::string& name, const std::string& groupName = "");
    MotionSensor*  addMotionSensor  (const std::string& name, const std::string& groupName = "");

    // Adapter: integrate an external (legacy) thermostat
    ThermostatAdapter* addExternalThermostat(const std::string& adapterName, const std::string& groupName = "");

    // ── Group management ──────────────────────────────────────
    Dgroup* createGroup(const std::string& groupName);
    void    addDeviceToGroup(D_component* device, const std::string& groupName);
    void    addGroupToGroup (Dgroup* child,        const std::string& parentName);

    // ── Individual device control ─────────────────────────────
    void turnOnDevice (D_component* device);
    void turnOffDevice(D_component* device);

    // ── Group control (via command + invoker) ─────────────────
    void turnOnAllLights();
    void turnOffAllLights();
    void turnOnGroup (const std::string& groupName);
    void turnOffGroup(const std::string& groupName);
    void undoLastCommand();

    // ── Automation (Strategy Pattern) ─────────────────────────
    void activateEnergySavingMode(const std::string& groupName);
    void activateComfortMode     (const std::string& groupName);

    // ── Observer wiring helpers ───────────────────────────────
    // Attach a light so it auto-turns-on when the sensor detects night motion
    void linkMotionToLight(MotionSensor* sensor, Light* light);
    // Attach a camera so it auto-records when door unlocks while armed
    void linkDoorLockToCamera(SmartDoorLock* lock, securityCam* cam);

    // ── Status / display ──────────────────────────────────────
    void printSystemStatus()  const;
    void printGroupStatus(const std::string& groupName) const;
};

#endif