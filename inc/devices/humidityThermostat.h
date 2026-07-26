#ifndef HUMIDITY_THERMOSTAT_H
#define HUMIDITY_THERMOSTAT_H
#include "devices/Thermostat.h"

class HumidityThermostat : public Thermostat {
    private:
        float currentHumidity;
        float targetHumidity;
    public:
        HumidityThermostat(const std::string& deviceName);
        void setCurrentHumidity(float humidity);
        void setTargetHumidity(float humidity);
        float getCurrentHumidity();
        float getTargetHumidity();
        std::string getStatus() const override;
        virtual ~HumidityThermostat() = default;    
};

#endif