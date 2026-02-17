#include "GameScene.h"

USING_NS_CC;

GameScene* GameScene::create(int levelId) {
    GameScene* scene = new (std::nothrow) GameScene();
    if (scene && scene->init(levelId)) {
        scene->autorelease();
        return scene;
    }
    CC_SAFE_DELETE(scene);
    return nullptr;
}

bool GameScene::init(int levelId) {
    if (!Scene::init()) return false;
    _controller = GameController::create(levelId);
    _controller->retain();
    auto gameView = _controller->getGameView();
    if (gameView) {
        this->addChild(gameView);
        CCLOG("GameView added to scene");
    }
    else {
        CCLOG("ERROR: gameView is null");
    }
    return true;
}