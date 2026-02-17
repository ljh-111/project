#ifndef __STACK_CONTROLLER_H__
#define __STACK_CONTROLLER_H__

#include "cocos2d.h"
#include "models/GameModel.h"
#include "views/GameView.h"
#include "managers/UndoManager.h"

class StackController : public cocos2d::Ref {
public:
    static StackController* create(GameModel* model, GameView* view, UndoManager* undoMgr);
    bool handleCardClick(int cardId);

private:
    GameModel* _gameModel;
    GameView* _gameView;
    UndoManager* _undoManager;
};

#endif