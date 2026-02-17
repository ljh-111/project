#include "GameController.h"
#include "configs/loaders/LevelConfigLoader.h"
#include "services/GameModelFromLevelGenerator.h"
#include "GameScene.h"
#include "audio/include/SimpleAudioEngine.h"
using namespace CocosDenshion;
USING_NS_CC;

GameController* GameController::create(int levelId) {
    GameController* ctl = new (std::nothrow) GameController();
    if (ctl && ctl->init(levelId)) {
        ctl->autorelease();
        return ctl;
    }
    CC_SAFE_DELETE(ctl);
    return nullptr;
}

bool GameController::init(int levelId) {

    // 预加载背景音乐（可选）
    SimpleAudioEngine::getInstance()->preloadBackgroundMusic("bg.mp3");
    // 播放背景音乐，true 表示循环
    SimpleAudioEngine::getInstance()->playBackgroundMusic("bg.mp3", true);
    loadLevel(levelId);

    _gameView = GameView::create(_gameModel.get());
    if (!_gameView) {
        CCLOG("Failed to create GameView");
        return false;
    }
    _gameView->setOnCardClickCallback([this](int cardId) { handleCardClick(cardId); });
    _gameView->addUndoButton([this]() { undo(); });

    _playFieldController = PlayFieldController::create(_gameModel.get(), _gameView, &_undoManager);
    _playFieldController->retain();
    _stackController = StackController::create(_gameModel.get(), _gameView, &_undoManager);
    _stackController->retain();

    return true;
}

void GameController::loadLevel(int levelId) {
    _gameModel = GameModelFromLevelGenerator::createTestModel();
}

void GameController::handleCardClick(int cardId) {
    CCLOG("GameController::handleCardClick: %d", cardId);
    auto card = _gameModel->getCardById(cardId);
    if (!card) {
        CCLOG("Card %d not found", cardId);
        return;
    }

    float y = card->getPosition().y;
    if (y > 1500) {
        // 顶部牌
        _stackController->handleCardClick(cardId);
    }
    else if (y > 500) {
        // 主牌区
        _playFieldController->handleCardClick(cardId);
    }
    else {
        // 备用牌
        _stackController->handleCardClick(cardId);
    }
}

void GameController::undo() {
    if (!_undoManager.canUndo()) {
        CCLOG("Nothing to undo");
        return;
    }

    UndoModel op = _undoManager.popUndo();
    CCLOG("Undo operation type: %d, card %d", (int)op.type, op.movedCardId);

    auto movedCard = _gameModel->getCardById(op.movedCardId);
    auto oldTopCard = _gameModel->getCardById(op.oldTopId);
    if (!movedCard || !oldTopCard) return;

    // 恢复卡片位置
    movedCard->setPosition(op.oldPosition);

    // 恢复顶部牌ID
    _gameModel->setTopTrayCardId(op.oldTopId);

    // 恢复翻牌状态
    movedCard->setFaceUp(op.wasFaceUp);

    // 播放反向移动动画
    _gameView->moveCard(op.movedCardId, op.oldPosition, 0.3f, [this, op, movedCard]() {
        _gameView->reorderCard(op.movedCardId, false); // 回到原区域
        _gameView->reorderCard(op.oldTopId, true);    // 原顶部牌恢复为顶部

        // 更新视图显示
        // 但需要手动调用 updateDisplay 确保盖牌显示正确
        auto view = _gameView->getCardView(op.movedCardId);
        if (view) view->updateDisplay();
        });
}

GameView* GameController::getGameView() const {
    return _gameView;
}