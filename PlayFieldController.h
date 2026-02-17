#ifndef __PLAYFIELD_CONTROLLER_H__
#define __PLAYFIELD_CONTROLLER_H__

#include "cocos2d.h"
#include "models/GameModel.h"
#include "views/GameView.h"
#include "managers/UndoManager.h"

class PlayFieldController : public cocos2d::Ref {
public:
    static PlayFieldController* create(GameModel* model, GameView* view, UndoManager* undoMgr);
    bool handleCardClick(int cardId);

private:
    GameModel* _gameModel;
    GameView* _gameView;
    UndoManager* _undoManager;

    bool tryMatchWithTray(int cardId);
};

#endif