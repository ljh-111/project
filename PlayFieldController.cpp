#include "PlayFieldController.h"
#include "models/UndoModel.h"

USING_NS_CC;

PlayFieldController* PlayFieldController::create(GameModel* model, GameView* view, UndoManager* undoMgr) {
    PlayFieldController* ctl = new (std::nothrow) PlayFieldController();
    if (ctl) {
        ctl->_gameModel = model;
        ctl->_gameView = view;
        ctl->_undoManager = undoMgr;
        ctl->autorelease();
        return ctl;
    }
    CC_SAFE_DELETE(ctl);
    return nullptr;
}

bool PlayFieldController::handleCardClick(int cardId) {
    CCLOG("PlayFieldController::handleCardClick: %d", cardId);
    return tryMatchWithTray(cardId);
}

bool PlayFieldController::tryMatchWithTray(int cardId) {
    auto card = _gameModel->getCardById(cardId);
    if (!card || !card->isFaceUp()) return false;

    int topId = _gameModel->getTopTrayCardId();
    if (topId == -1) return false;
    auto topCard = _gameModel->getCardById(topId);
    if (!topCard) return false;

    int diff = abs(card->getFaceValue() - topCard->getFaceValue());
    if (diff != 1) {
        CCLOG("Diff is %d, need 1", diff);
        return false;
    }

    // 记录撤销
    UndoModel undo;
    undo.type = UndoType::MATCH;
    undo.movedCardId = cardId;
    undo.oldPosition = card->getPosition();
    undo.newPosition = topCard->getPosition();
    undo.oldTopId = topId;
    undo.newTopId = cardId;
    undo.wasFaceUp = card->isFaceUp(); // true，但记录以便通用

    _undoManager->recordOperation(undo);

    // 更新模型
    card->setPosition(topCard->getPosition());
    _gameModel->setTopTrayCardId(cardId);

    // 播放动画
    _gameView->moveCard(cardId, topCard->getPosition(), 0.3f, [this, cardId]() {
        _gameView->reorderCard(cardId, true);
        CCLOG("Card %d matched to top", cardId);
        });

    return true;
}