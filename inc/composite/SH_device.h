#ifndef SH_DEVICE_H
#define SH_DEVICE_H
#include "D_component.h"
#include <string>

class SH_device : public D_component {
    protected:
        std::string name;
        std::string status;
        bool On;
    public:
        SH_device(const std::string& deviceName);
        void turnOn() override;
        void turnOff() override;
        std::string getStatus() const override;
        bool isOn();
        virtual ~SH_device() = default;   
};

#endif