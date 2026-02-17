#ifndef __UNDO_MANAGER_H__
#define __UNDO_MANAGER_H__

#include "models/UndoModel.h"
#include <vector>

class UndoManager {
public:
    void recordOperation(const UndoModel& op);
    bool canUndo() const;
    UndoModel popUndo();
    
private:
    std::vector<UndoModel> _undoStack;
};

#endif