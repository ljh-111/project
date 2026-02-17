#ifndef __GAME_SCENE_H__
#define __GAME_SCENE_H__

#include "cocos2d.h"
#include "controllers/GameController.h"

class GameScene : public cocos2d::Scene {
public:
    static GameScene* create(int levelId);
    bool init(int levelId);
    
private:
    GameController* _controller;
};

#endif