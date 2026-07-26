#ifndef HALLOGEN_H
#define HALLOGEN_H

#include "devices/Light.h"

class Hallogen : public Light {
    private:
        int HLwatts;
        int heatOutput;
        int colorTemp; //in kelvin (1000-4000 is warm  , 4000-5000 is warm white, 5000-6500 is daylight, above 6500 is cool)
    public:
        Hallogen(const std::string& name, const int watts, const int heatOutput);
        void setColorTemperature(int temperature);
        std::string getColorTemperatureString() const;
        int getWatts();
        int getHeatOutput();
        std::string getStatus() const override;
        virtual ~Hallogen() = default;
};

#endif