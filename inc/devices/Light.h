#ifndef LIGHT_H
#define LIGHT_H

#include "../composite/SH_device.h"
#include "../observer/Iobserver.h"

class Light : public SH_device, public Iobserver {
    protected:
        int brightnessLevel; //  (0-100)
    public:
        Light(const std::string& name);
        void setBrightness(int bl);
        int getBrightness();
        void dimBy(int dimvalue);
        void increaseBrightness(int bl);
        void turnOn() override;
        void turnOff() override;
        void update(ISubject* subject) override;
        virtual ~Light() = default;
};

#endif