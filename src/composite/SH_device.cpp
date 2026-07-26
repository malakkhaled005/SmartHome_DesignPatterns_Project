#include "composite/SH_device.h"
#include <iostream>
using namespace std;
SH_device::SH_device(const string& devicename){
    name = devicename;
    status ="Off";
    On = false;
}
void SH_device::turnOn(){
    status = "On";
    On = true;
    cout << "Turning on : " << name << endl;
}

void SH_device::turnOff(){
    status = "Off";
    On = false;
    cout << "Turning off : " << name << endl;
}

string SH_device::getStatus() const{
    return name + " is " + status;
}

bool SH_device::isOn() {
    return On;
}