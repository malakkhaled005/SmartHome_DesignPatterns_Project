#ifndef AUTOMATIONSTRATEGY_H
#define AUTOMATIONSTRATEGY_H

#include "../composite/Dgroup.h"

class AutomationStrategy {
public:
    virtual void apply(Dgroup* group) = 0;

    virtual ~AutomationStrategy() = default;
};

#endif