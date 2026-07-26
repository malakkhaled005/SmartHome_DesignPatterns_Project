#ifndef WIRELESSCAM_H
#define WIRELESSCAM_H
#include "devices/securityCam.h"

class wirelessCam : public securityCam {
    private:
        bool isConnectedToWiFi;
        int batteryLevel;
        bool isCharging;
    public:
        wirelessCam(const std::string& devicename);
        void connectToWiFi(const std::string& password);
        void disconnectFromWiFi();
        void startCharging();
        void stopCharging();
        int getBatteryLevel();
        void tickBattery();
        bool isChargingStatus();
        ~wirelessCam() = default;

};
#endif