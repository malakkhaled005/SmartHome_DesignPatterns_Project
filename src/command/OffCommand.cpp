#include "command/OffCommand.h"

OffCommand::OffCommand(D_component* comp)
    : component(comp) {}

void OffCommand::execute() {
    component->turnOff();
}

void OffCommand::undo() {
    component->turnOn();
}