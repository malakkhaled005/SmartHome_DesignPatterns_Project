#ifndef WIREDCAM_H
#define WIREDCAM_H
#include "devices/securityCam.h"
class wiredCam : public securityCam {
    private:
        std:: string cableType;
        float cableLength;
        int volts;
        bool isCableConnected;
    public:
        wiredCam(const std::string& devicename, const std::string& cableType, float cableLength, int volts);
        std::string displaywiredCamInfo() const;
        void turnOn() override;
        void turnOff() override;
        ~wiredCam() = default;
};

#endif
            


