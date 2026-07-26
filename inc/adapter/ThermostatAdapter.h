#ifndef THERMOSTATADAPTER_H
#define THERMOSTATADAPTER_H

#include "../composite/D_component.h"
#include "externalThermostat.h"

class ThermostatAdapter : public D_component {
private:
    ExternalThermostat* externalDevice;
    std::string name;

public:
    ThermostatAdapter(ExternalThermostat* device, const std::string& name);

    void turnOn() override;
    void turnOff() override;
    std::string getStatus() const override;

    void setTemperature(double temp);

    ~ThermostatAdapter() override = default;
};

#endif