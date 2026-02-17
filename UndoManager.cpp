#include "UndoManager.h"

void UndoManager::recordOperation(const UndoModel& op) {
    _undoStack.push_back(op);
}

bool UndoManager::canUndo() const {
    return !_undoStack.empty();
}

UndoModel UndoManager::popUndo() {
    if (_undoStack.empty()) return UndoModel{};
    UndoModel last = _undoStack.back();
    _undoStack.pop_back();
    return last;
}