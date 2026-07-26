#ifndef INVOKER_H
#define INVOKER_H

#include "command/Command.h"
#include <stack>

class Invoker {
private:
    std::stack<Command*> history;

public:
    void executeCommand(Command* cmd);
    void undoLast();
};

#endif