#ifndef LEDS_H
#define LEDS_H
#include "devices/Light.h"
using namespace std;
class LEDs : public Light {
    private:
        bool RGB;
        bool dynamicEffects;
    public:
        LEDs(const string& name);
        void enableRGB();
        void setRGBColor(int r, int g, int b);
        void enableDynamicEffects();
        string getStatus() const override;
        virtual ~LEDs() = default;    

};

#endif