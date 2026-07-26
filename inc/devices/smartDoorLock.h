#ifndef SMARTDOORLOCK_H
#define SMARTDOORLOCK_H
#include "../composite/SH_device.h"
#include "../observer/Isubject.h"
#include "../observer/Iobserver.h"
#include <vector>

class SmartDoorLock : public SH_device, public ISubject {
    private:
        std::vector<Iobserver*> observers;
        bool Locked;
        bool armed;
    public:
        SmartDoorLock(const std::string& deviceName);
        void lock();
        void unlock();
        bool IsLocked() const;
        bool IsArmed() const;
        void arm();
        void disarm();
        void attach(Iobserver* observer) override;
        void detach(Iobserver* observer) override;
        void notify() override;
        std::string getStatus() const override;
        virtual ~SmartDoorLock() = default;    
};
#endif