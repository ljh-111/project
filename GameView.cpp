#include "GameView.h"
#include "cocos2d.h"
#include "utils/MathUtils.h"

USING_NS_CC;

GameView* GameView::create(GameModel* model) {
    GameView* view = new (std::nothrow) GameView();
    if (view && view->init(model)) {
        view->autorelease();
        return view;
    }
    CC_SAFE_DELETE(view);
    return nullptr;
}

bool GameView::init(GameModel* model) {
    if (!Layer::init()) return false;
    _model = model;

    // 添加游戏背景图片
    auto background = Sprite::create("background.png");
    if (background) {
        Size visibleSize = Director::getInstance()->getVisibleSize();
        background->setScale(visibleSize.width / background->getContentSize().width,
            visibleSize.height / background->getContentSize().height);
        background->setPosition(visibleSize.width / 2, visibleSize.height / 2);
        this->addChild(background, -10);
    }
    else {
        CCLOG("Failed to load background image");
    }

    // 触摸监听
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = CC_CALLBACK_2(GameView::onTouchBegan, this);
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

    buildViews();
    addUndoButton(nullptr);

    return true;
}

void GameView::buildViews() {
    CCLOG("GameView::buildViews: total cards = %zu", _model->getAllCards().size());
    for (auto& card : _model->getAllCards()) {
        CardView* view = CardView::create(card.get());
        if (view) {
            view->setPosition(card->getPosition());
            this->addChild(view);
            _cardViews[card->getId()] = view;
            CCLOG("Card %d placed at (%.1f, %.1f)", card->getId(), card->getPosition().x, card->getPosition().y);
        }
        else {
            CCLOG("Failed to create CardView for card %d", card->getId());
        }
    }
}

void GameView::moveCard(int cardId, const Vec2& dest, float duration, const std::function<void()>& callback) {
    auto view = getCardView(cardId);
    if (view) {
        view->moveTo(dest, duration, callback);
    }
}

void GameView::reorderCard(int cardId, bool toTop) {
    auto view = getCardView(cardId);
    if (view) {
        if (toTop) {
            view->setLocalZOrder(100);
        }
        else {
            view->setLocalZOrder(0);
        }
    }
}

CardView* GameView::getCardView(int cardId) const {
    auto it = _cardViews.find(cardId);
    return (it != _cardViews.end()) ? it->second : nullptr;
}

bool GameView::onTouchBegan(Touch* touch, Event* event) {
    Vec2 pos = touch->getLocation();
    for (auto& pair : _cardViews) {
        CardView* view = pair.second;
        if (view->getBoundingBox().containsPoint(pos)) {
            CCLOG("Touched card %d", pair.first); // 添加日志
            if (_onCardClick) {
                _onCardClick(pair.first);
            }
            return true;
        }
    }
    CCLOG("Touched empty area");
    return false;
}

void GameView::addUndoButton(const std::function<void()>& callback) {
    auto undoItem = MenuItemFont::create("回退", [callback](Ref* sender) {
        if (callback) callback();
        });
    undoItem->setPosition(Vec2(100, 2000));

    auto menu = Menu::create(undoItem, nullptr);
    menu->setPosition(Vec2::ZERO);
    this->addChild(menu, 100);
}

void GameView::setOnCardClickCallback(const std::function<void(int)>& callback) {
    _onCardClick = callback;
}