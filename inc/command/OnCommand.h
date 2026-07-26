#ifndef ONCOMMAND_H
#define ONCOMMAND_H

#include "command/Command.h"
#include "../composite/D_component.h"

class OnCommand : public Command {
private:
    D_component* component;

public:
    OnCommand(D_component* comp);

    void execute() override;
    void undo() override;

    ~OnCommand() = default;
};

#endif