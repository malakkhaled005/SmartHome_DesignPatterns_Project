#include "strategy/AutomationController.h"

AutomationController::AutomationController()
    : strategy(nullptr) {}

void AutomationController::setStrategy(AutomationStrategy* s) {
    strategy = s;
}

void AutomationController::execute(Dgroup* group) {
    if (strategy) {
        strategy->apply(group);
    }
}