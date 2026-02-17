#ifndef __CARD_VIEW_H__
#define __CARD_VIEW_H__

#include "cocos2d.h"
#include "models/CardModel.h"
#include <functional>

class CardView : public cocos2d::Node {
public:
    static CardView* create(const CardModel* model);
    void moveTo(const cocos2d::Vec2& pos, float duration, const std::function<void()>& callback = nullptr);
    const CardModel* getModel() const { return _model; }
    void setModel(const CardModel* model) { _model = model; updateDisplay(); }
    void updateDisplay();

private:
    const CardModel* _model;
    cocos2d::Sprite* _bgSprite;   // 背景图片
    cocos2d::Sprite* _rankSprite; // 点数图片
    cocos2d::Sprite* _suitSprite; // 花色图片
    bool init(const CardModel* model);
};

#endif