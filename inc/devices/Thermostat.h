#ifndef THERMOSTAT_H
#define THERMOSTAT_H
#include "../composite/SH_device.h"

class Thermostat : public SH_device{
    protected:
        float currentTemp;
        float targetTemp;
        std::string mode; // "Heating", "Cooling"
    public:
        Thermostat(const std::string& deviceName);
        void setCurrentTemp(float temp);
        void setTargetTemp(float temp);
        void setMode(const std::string& newMode);
        std::string getStatus() const override;
        float getCurrentTemp();
        float getTargetTemp();
        virtual ~Thermostat() = default;    
};

#endif