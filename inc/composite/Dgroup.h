#ifndef DGROUP_H
#define DGROUP_H
#include "D_component.h"
#include <vector>
#include <string>
class Dgroup : public D_component {
    private:
        std::vector<D_component*> devices;
        std::string groupName;
    public:
        Dgroup(const std::string& name);
        void addDevice(D_component* component);
        void removeDevice(D_component* component);
        void turnOn() override;
        void turnOff() override;
        std::string getStatus() const override;
        std::string getGroupName() const;
        const std::vector<D_component*>& getDevices() const;
        ~Dgroup() override = default;
};

#endif