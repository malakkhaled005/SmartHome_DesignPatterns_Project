#include "strategy/ComfortMode.h"
#include <iostream>
using namespace std;

void ComfortMode::apply(Dgroup* group) {
    cout << "Applying Comfort Mode...,preset devices settings unchanged" << endl;

    // preserve current state of all devices "preset specs" fana ma3rft4 a3ml eh 
    const auto& devices = group->getDevices();

    for (auto device : devices) {
        cout << device->getStatus() << endl;
    }
}