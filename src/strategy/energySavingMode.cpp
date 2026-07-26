#include "strategy/energySavingMode.h"
#include "devices/Light.h"
#include "devices/Thermostat.h"
#include <iostream>

using namespace std;

void energySavingMode::apply(Dgroup* group) {
    cout << "Applying Energy Saving Mode..." << endl;

    const auto& devices = group->getDevices();

    for (auto device : devices) {

    
        Light* light = dynamic_cast<Light*>(device);
        if (light) {

            if(light->isOn()){
                light->setBrightness(20);  
            }
            continue;
        }

        
        Thermostat* thermo = dynamic_cast<Thermostat*>(device);
        if (thermo) {
            thermo->turnOff();  // save energy
            continue;
        }
    }
}

