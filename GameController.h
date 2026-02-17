#ifndef __GAME_CONTROLLER_H__
#define __GAME_CONTROLLER_H__

#include "cocos2d.h"
#include "models/GameModel.h"
#include "views/GameView.h"
#include "controllers/PlayFieldController.h"
#include "controllers/StackController.h"
#include "managers/UndoManager.h"

class GameController : public cocos2d::Ref {
public:
    static GameController* create(int levelId);
    bool init(int levelId);

    void handleCardClick(int cardId);
    void undo();

    GameView* getGameView() const;  // 只声明，不实现

private:
    std::unique_ptr<GameModel> _gameModel;
    GameView* _gameView;
    UndoManager _undoManager;
    PlayFieldController* _playFieldController;
    StackController* _stackController;

    void loadLevel(int levelId);
};

#endif