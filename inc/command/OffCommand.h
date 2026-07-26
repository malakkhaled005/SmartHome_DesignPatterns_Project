#ifndef OFFCOMMAND_H
#define OFFCOMMAND_H

#include "command/command.h"
#include "../composite/D_component.h"

class OffCommand : public Command {
private:
    D_component* component;

public:
    OffCommand(D_component* comp);

    void execute() override;
    void undo() override;

    ~OffCommand() = default;
};

#endif