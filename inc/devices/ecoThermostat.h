#ifndef ECO_THERMOSTAT_H
#define ECO_THERMOSTAT_H
#include "devices/Thermostat.h"

class ecoThermostat : public Thermostat {
    private:
        bool ecoMode;
        float ecoHeatingTemp;
        float ecoCoolingTemp;

    public:
        ecoThermostat(const std::string& deviceName);
        void enableEcoMode();
        void disableEcoMode();
        std::string getStatus() const override;
        virtual ~ecoThermostat() = default;    
};

#endif