#include "command/Invoker.h"

void Invoker::executeCommand(Command* cmd) {
    cmd->execute();
    history.push(cmd);
}

void Invoker::undoLast() {
    if (!history.empty()) {
        Command* last = history.top();
        history.pop();
        last->undo();
    }
}