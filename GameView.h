#ifndef __GAME_VIEW_H__
#define __GAME_VIEW_H__

#include "cocos2d.h"
#include "models/GameModel.h"
#include "views/CardView.h"
#include <unordered_map>
#include <functional>

class GameView : public cocos2d::Layer {
public:
    static GameView* create(GameModel* model);
    bool init(GameModel* model);

    void buildViews();
    void moveCard(int cardId, const cocos2d::Vec2& dest, float duration = 0.3f, const std::function<void()>& callback = nullptr);
    void reorderCard(int cardId, bool toTop);
    CardView* getCardView(int cardId) const;

    void setOnCardClickCallback(const std::function<void(int)>& callback);
    void addUndoButton(const std::function<void()>& callback);

private:
    GameModel* _model;
    std::unordered_map<int, CardView*> _cardViews;
    std::function<void(int)> _onCardClick;

    bool onTouchBegan(cocos2d::Touch* touch, cocos2d::Event* event);
};

#endif