#include "StackController.h"
#include "models/UndoModel.h"

USING_NS_CC;

StackController* StackController::create(GameModel* model, GameView* view, UndoManager* undoMgr) {
    StackController* ctl = new (std::nothrow) StackController();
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

bool StackController::handleCardClick(int cardId) {
    CCLOG("StackController::handleCardClick: %d", cardId);
    auto card = _gameModel->getCardById(cardId);
    if (!card) return false;

    // 如果牌是盖着的，则翻开并移动到顶部
    if (!card->isFaceUp()) {
        int topId = _gameModel->getTopTrayCardId();
        if (topId == -1) {
            CCLOG("No top tray card");
            return false;
        }
        auto topCard = _gameModel->getCardById(topId);
        if (!topCard) return false;

        // 记录撤销操作
        UndoModel undo;
        undo.type = UndoType::REPLACE_TRAY;
        undo.movedCardId = cardId;
        undo.oldPosition = card->getPosition();
        undo.newPosition = topCard->getPosition();
        undo.oldTopId = topId;
        undo.newTopId = cardId;
        undo.wasFaceUp = card->isFaceUp(); // false，因为盖牌

        _undoManager->recordOperation(undo);

        // 更新模型：翻开并移动到顶部位置
        card->setFaceUp(true);
        card->setPosition(topCard->getPosition());
        _gameModel->setTopTrayCardId(cardId);

        // 播放动画
        _gameView->moveCard(cardId, topCard->getPosition(), 0.3f, [this, cardId]() {
            // 动画完成后，更新视图显示（翻开状态已在 moveCard 中由 updateDisplay 自动处理）
            _gameView->reorderCard(cardId, true);
            CCLOG("Card %d moved to top and flipped", cardId);
            });

        return true;
    }

    // 如果是翻开的牌，可以处理其他逻辑（如替换顶部牌，暂不实现）
    return false;
}