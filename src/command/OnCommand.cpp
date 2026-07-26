#include "command/OnCommand.h"

OnCommand::OnCommand(D_component* comp)
    : component(comp) {}

void OnCommand::execute() {
    component->turnOn();
}

void OnCommand::undo() {
    component->turnOff();
}