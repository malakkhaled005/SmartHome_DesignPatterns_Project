#ifndef D_COMPONENT_H
#define D_COMPONENT_H
#include <string>
class D_component {
public:
    virtual void turnOn() = 0;
    virtual void turnOff() = 0;
    virtual std::string getStatus() const = 0;
    virtual ~D_component() = default;
    
};

#endif 
