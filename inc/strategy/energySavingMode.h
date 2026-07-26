#ifndef ENERGYSAVINGMODE_H
#define ENERGYSAVINGMODE_H

#include "AutomationStrategy.h"

class energySavingMode : public AutomationStrategy {
public:
    void apply(Dgroup* group) override;

    ~energySavingMode() = default;
};

#endif