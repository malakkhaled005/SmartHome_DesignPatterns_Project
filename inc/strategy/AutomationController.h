#ifndef AUTOMATIONCONTROLLER_H
#define AUTOMATIONCONTROLLER_H

#include "AutomationStrategy.h"

class AutomationController {
private:
    AutomationStrategy* strategy;

public:
    AutomationController();

    void setStrategy(AutomationStrategy* s);
    void execute(Dgroup* group);
};

#endif