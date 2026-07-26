#ifndef EXTERNAL_THERMOSTAT_H
#define EXTERNAL_THERMOSTAT_H
#include <string>

class ExternalThermostat {
    private :
        bool power;
        float temp;
    public:
        ExternalThermostat();
        void powerOn();
        void powerOff();
        void adjustTemperature(float newTemp);
        std::string getexternalStatus() const;  
};
#endif         