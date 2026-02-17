#include "CardView.h"
#include "cocos2d.h"

USING_NS_CC;

CardView* CardView::create(const CardModel* model) {
    CardView* view = new (std::nothrow) CardView();
    if (view && view->init(model)) {
        view->autorelease();
        return view;
    }
    CC_SAFE_DELETE(view);
    return nullptr;
}

bool CardView::init(const CardModel* model) {
    if (!Node::init()) return false;
    _model = model;

    setContentSize(Size(140, 200));

    // 创建背景精灵（如果图片不存在，则用纯色后备）
    _bgSprite = Sprite::create("card_bg.png");
    if (!_bgSprite) {
        CCLOG("Warning: card_bg.png not found, using fallback color");
        auto fallback = LayerColor::create(Color4B::GRAY, 140, 200);
        fallback->setPosition(Vec2::ZERO);
        addChild(fallback);
        _bgSprite = Sprite::create(); // 创建一个空精灵，避免后续 nullptr 崩溃
    }
    if (_bgSprite) {
        _bgSprite->setPosition(70, 100);
        addChild(_bgSprite);
    }

    // 点数图片
    _rankSprite = Sprite::create();
    if (_rankSprite) {
        _rankSprite->setPosition(70, 100);
        addChild(_rankSprite);
    }

    // 花色图片
    _suitSprite = Sprite::create();
    if (_suitSprite) {
        _suitSprite->setPosition(110, 40);
        addChild(_suitSprite);
    }

    // 边框
    auto draw = DrawNode::create();
    draw->drawRect(Vec2(2, 2), Vec2(138, 198), Color4F::BLACK);
    addChild(draw);

    updateDisplay();
    return true;
}

void CardView::updateDisplay() {
    if (!_model) return;

    bool faceUp = _model->isFaceUp();

    // 设置背景
    std::string bgFile = faceUp ? "card_bg.png" : "card_back.png";
    _bgSprite->setTexture(bgFile);
    if (_bgSprite->getTexture()) {
        float scaleX = getContentSize().width / _bgSprite->getContentSize().width;
        float scaleY = getContentSize().height / _bgSprite->getContentSize().height;
        _bgSprite->setScale(scaleX, scaleY);
    }

    // 点数图和花色图只在翻开时显示
    _rankSprite->setVisible(faceUp);
    _suitSprite->setVisible(faceUp);

    if (faceUp) {
        CardSuitType suit = _model->getSuit();
        bool isRed = (suit == CST_HEARTS || suit == CST_DIAMONDS);
        const char* colorPrefix = isRed ? "big_red_" : "big_black_";

        // 点数转换
        int fv = _model->getFaceValue();
        std::string rankStr;
        if (fv == CFT_ACE) rankStr = "A";
        else if (fv >= CFT_TWO && fv <= CFT_NINE) rankStr = std::to_string(fv + 1);
        else if (fv == CFT_TEN) rankStr = "10";
        else if (fv == CFT_JACK) rankStr = "J";
        else if (fv == CFT_QUEEN) rankStr = "Q";
        else if (fv == CFT_KING) rankStr = "K";

        std::string rankFile = colorPrefix + rankStr + ".png";
        _rankSprite->setTexture(rankFile);
        if (_rankSprite->getTexture()) {
            _rankSprite->setScale(0.6f); // 根据需要调整
        }

        // 花色图片
        const char* suitFile = nullptr;
        switch (suit) {
        case CST_CLUBS:    suitFile = "club.png"; break;
        case CST_DIAMONDS: suitFile = "diamond.png"; break;
        case CST_HEARTS:   suitFile = "heart.png"; break;
        case CST_SPADES:   suitFile = "spade.png"; break;
        default: suitFile = "";
        }
        if (suitFile) {
            _suitSprite->setTexture(suitFile);
            if (_suitSprite->getTexture()) {
                _suitSprite->setScale(0.4f);
            }
        }
    }
}

void CardView::moveTo(const Vec2& pos, float duration, const std::function<void()>& callback) {
    auto move = MoveTo::create(duration, pos);
    if (callback) {
        auto seq = Sequence::create(move, CallFunc::create(callback), nullptr);
        runAction(seq);
    }
    else {
        runAction(move);
    }
}