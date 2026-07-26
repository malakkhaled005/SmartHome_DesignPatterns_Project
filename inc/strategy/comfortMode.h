#ifndef COMFORTMODE_H
#define COMFORTMODE_H

#include "AutomationStrategy.h"

class ComfortMode : public AutomationStrategy {
public:
    void apply(Dgroup* group) override;

    ~ComfortMode() = default;
};

#endif