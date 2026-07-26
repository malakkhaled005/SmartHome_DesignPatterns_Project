#include "facade/SHfacade.h"
#include <iostream>
#include <algorithm>
using namespace std;

// ── Lifecycle ────────────────────────────────────────────────────────────────

SHfacade::SHfacade() : factory(new AmazonFactory()) {
    cout << "Smart Home System initialised (brand: Amazon).\n";
}

SHfacade::~SHfacade() {
    for (auto d : allDevices) delete d;
    for (auto g : allGroups)  delete g;
    delete factory;
}

// ── Brand ────────────────────────────────────────────────────────────────────

void SHfacade::setBrand(const string& brand) {
    delete factory;
    if (brand == "Apple") {
        factory = new AppleFactory();
        cout << "Brand switched to Apple.\n";
    } else {
        factory = new AmazonFactory();
        cout << "Brand switched to Amazon.\n";
    }
}

// ── Group helpers ─────────────────────────────────────────────────────────────

Dgroup* SHfacade::findGroup(const string& name) {
    for (auto g : allGroups)
        if (g->getGroupName() == name) return g;
    return nullptr;
}

Dgroup* SHfacade::createGroup(const string& name) {
    if (findGroup(name)) {
        cout << "Group [" << name << "] already exists.\n";
        return findGroup(name);
    }
    Dgroup* g = new Dgroup(name);
    allGroups.push_back(g);
    cout << "Group [" << name << "] created.\n";
    return g;
}

void SHfacade::addDeviceToGroup(D_component* device, const string& groupName) {
    Dgroup* g = findGroup(groupName);
    if (!g) { cout << "Group [" << groupName << "] not found.\n"; return; }
    g->addDevice(device);
}

void SHfacade::addGroupToGroup(Dgroup* child, const string& parentName) {
    Dgroup* p = findGroup(parentName);
    if (!p) { cout << "Parent group [" << parentName << "] not found.\n"; return; }
    p->addDevice(child);
}

// ── Device creation ───────────────────────────────────────────────────────────

Light* SHfacade::addLED(const string& name, const string& groupName) {
    Light* d = factory->createLED(name);
    allDevices.push_back(d);
    if (!groupName.empty()) addDeviceToGroup(d, groupName);
    return d;
}

Light* SHfacade::addHallogen(const string& name, const string& groupName) {
    Light* d = factory->createHallogen(name);
    allDevices.push_back(d);
    if (!groupName.empty()) addDeviceToGroup(d, groupName);
    return d;
}

Thermostat* SHfacade::addEcoThermostat(const string& name, const string& groupName) {
    Thermostat* d = factory->createEcoThermostat(name);
    allDevices.push_back(d);
    if (!groupName.empty()) addDeviceToGroup(d, groupName);
    return d;
}

Thermostat* SHfacade::addHumidityThermostat(const string& name, const string& groupName) {
    Thermostat* d = factory->createHumidityThermostat(name);
    allDevices.push_back(d);
    if (!groupName.empty()) addDeviceToGroup(d, groupName);
    return d;
}

securityCam* SHfacade::addWiredCam(const string& name, const string& groupName) {
    securityCam* d = factory->createWiredCam(name);
    allDevices.push_back(d);
    if (!groupName.empty()) addDeviceToGroup(d, groupName);
    return d;
}

securityCam* SHfacade::addWirelessCam(const string& name, const string& groupName) {
    securityCam* d = factory->createWirelessCam(name);
    allDevices.push_back(d);
    if (!groupName.empty()) addDeviceToGroup(d, groupName);
    return d;
}

SmartDoorLock* SHfacade::addDoorLock(const string& name, const string& groupName) {
    SmartDoorLock* d = factory->createDoorLock(name);
    allDevices.push_back(d);
    if (!groupName.empty()) addDeviceToGroup(d, groupName);
    return d;
}

MotionSensor* SHfacade::addMotionSensor(const string& name, const string& groupName) {
    MotionSensor* d = factory->createMotionSensor(name);
    allDevices.push_back(d);
    if (!groupName.empty()) addDeviceToGroup(d, groupName);
    return d;
}

ThermostatAdapter* SHfacade::addExternalThermostat(const string& adapterName, const string& groupName) {
    ExternalThermostat* ext = new ExternalThermostat();       // legacy device
    ThermostatAdapter*  adapter = new ThermostatAdapter(ext, adapterName);
    allDevices.push_back(adapter);
    // Note: ext is owned by adapter (we rely on adapter's destructor)
    if (!groupName.empty()) addDeviceToGroup(adapter, groupName);
    cout << "External thermostat [" << adapterName << "] adapted and added.\n";
    return adapter;
}

// ── Device control ────────────────────────────────────────────────────────────

void SHfacade::turnOnDevice(D_component* device) {
    OnCommand* cmd = new OnCommand(device);
    invoker.executeCommand(cmd);
}

void SHfacade::turnOffDevice(D_component* device) {
    OffCommand* cmd = new OffCommand(device);
    invoker.executeCommand(cmd);
}

void SHfacade::turnOnAllLights() {
    cout << "\n--- Turning ON all lights ---\n";
    for (auto d : allDevices) {
        Light* l = dynamic_cast<Light*>(d);
        if (l) { OnCommand* cmd = new OnCommand(l); invoker.executeCommand(cmd); }
    }
}

void SHfacade::turnOffAllLights() {
    cout << "\n--- Turning OFF all lights ---\n";
    for (auto d : allDevices) {
        Light* l = dynamic_cast<Light*>(d);
        if (l) { OffCommand* cmd = new OffCommand(l); invoker.executeCommand(cmd); }
    }
}

void SHfacade::turnOnGroup(const string& groupName) {
    Dgroup* g = findGroup(groupName);
    if (!g) { cout << "Group [" << groupName << "] not found.\n"; return; }
    OnCommand* cmd = new OnCommand(g);
    invoker.executeCommand(cmd);
}

void SHfacade::turnOffGroup(const string& groupName) {
    Dgroup* g = findGroup(groupName);
    if (!g) { cout << "Group [" << groupName << "] not found.\n"; return; }
    OffCommand* cmd = new OffCommand(g);
    invoker.executeCommand(cmd);
}

void SHfacade::undoLastCommand() {
    cout << "\n--- Undoing last command ---\n";
    invoker.undoLast();
}

// ── Automation ────────────────────────────────────────────────────────────────

void SHfacade::activateEnergySavingMode(const string& groupName) {
    Dgroup* g = findGroup(groupName);
    if (!g) { cout << "Group [" << groupName << "] not found.\n"; return; }
    controller.setStrategy(&energyStrategy);
    controller.execute(g);
}

void SHfacade::activateComfortMode(const string& groupName) {
    Dgroup* g = findGroup(groupName);
    if (!g) { cout << "Group [" << groupName << "] not found.\n"; return; }
    controller.setStrategy(&comfortStrategy);
    controller.execute(g);
}

// ── Observer wiring ───────────────────────────────────────────────────────────

void SHfacade::linkMotionToLight(MotionSensor* sensor, Light* light) {
    sensor->attach(light);
    cout << "Motion sensor linked to light [" << light->getStatus().substr(0,20) << "...].\n";
}

void SHfacade::linkDoorLockToCamera(SmartDoorLock* lock, securityCam* cam) {
    lock->attach(cam);
    cout << "Door lock linked to camera.\n";
}

// ── Status ────────────────────────────────────────────────────────────────────

void SHfacade::printSystemStatus() const {
    cout << "\n========== SMART HOME SYSTEM STATUS ==========\n";
    cout << "Total standalone devices: " << allDevices.size() << "\n";
    cout << "Total groups            : " << allGroups.size()  << "\n";
    cout << "----------------------------------------------\n";
    for (auto g : allGroups)
        cout << g->getStatus() << "\n";
    cout << "==============================================\n";
}

void SHfacade::printGroupStatus(const string& groupName) const {
    for (auto g : allGroups) {
        if (g->getGroupName() == groupName) {
            cout << g->getStatus();
            return;
        }
    }
    cout << "Group [" << groupName << "] not found.\n";
}