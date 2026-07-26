#ifndef MOTIONSENSOR_H
#define MOTIONSENSOR_H
#include "../composite/SH_device.h"
#include "../observer/Isubject.h"
#include "../observer/Iobserver.h"
#include <vector>

class MotionSensor : public SH_device, public ISubject {
    private:
        int sensitivity; //scale 1-10
        std::vector<Iobserver*> observers;
        bool motionDetected;
        bool isNight;
    public:
        MotionSensor(const std::string& deviceName);
        void detectMotion(bool night);
        bool getIsNight() const;
        bool isMotionDetected() const;
        void attach(Iobserver* observer) override;
        void detach(Iobserver* observer) override;
        void notify() override;
        std::string getStatus() const override;
        void setSensitivity(int level);
        int getSensitivity();
        virtual ~MotionSensor() = default;    
};

#endif