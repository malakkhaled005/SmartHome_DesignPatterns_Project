#include "composite/Dgroup.h"
#include <iostream>
#include <algorithm>
using namespace std;

Dgroup::Dgroup(const string& name ){
    groupName = name;
}

void Dgroup::addDevice(D_component* component){
    devices.push_back(component);
}

void Dgroup::removeDevice(D_component* component){
    devices.erase(remove(devices.begin(), devices.end(), component), devices.end());
}

void Dgroup::turnOn(){
    cout << "Turning on group: " << groupName << endl;
    for (auto device : devices) {
        device->turnOn();
    }
}

void Dgroup::turnOff(){
    cout << "Turning off group: " << groupName << endl;
    for (auto device : devices) {
        device->turnOff();
    }
}

string Dgroup::getStatus() const{
    string status = "Group: " + groupName + " contains " + to_string(devices.size()) + " devices." + "\n";
    for (auto device : devices) {
        status += "  - " + device->getStatus() + "\n";
    }
    return status;
}

string Dgroup::getGroupName() const {
    return groupName;
}

const std::vector<D_component*>& Dgroup::getDevices() const {
    return devices;
}