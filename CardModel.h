#ifndef __CARD_MODEL_H__
#define __CARD_MODEL_H__

#include "cocos2d.h"

// 花色类型
enum CardSuitType
{
    CST_NONE = -1,
    CST_CLUBS,      // 梅花
    CST_DIAMONDS,   // 方块
    CST_HEARTS,     // 红桃
    CST_SPADES,     // 黑桃
    CST_NUM_CARD_SUIT_TYPES
};

// 正面类型
enum CardFaceType
{
    CFT_NONE = -1,
    CFT_ACE,
    CFT_TWO,
    CFT_THREE,
    CFT_FOUR,
    CFT_FIVE,
    CFT_SIX,
    CFT_SEVEN,
    CFT_EIGHT,
    CFT_NINE,
    CFT_TEN,
    CFT_JACK,
    CFT_QUEEN,
    CFT_KING,
    CFT_NUM_CARD_FACE_TYPES
};

class CardModel {
public:
    CardModel(int id, CardSuitType suit, CardFaceType face, const cocos2d::Vec2& pos);

    int getId() const { return _id; }
    CardSuitType getSuit() const { return _suit; }
    CardFaceType getFace() const { return _face; }
    int getFaceValue() const { return static_cast<int>(_face); } // 返回枚举整数值
    const cocos2d::Vec2& getPosition() const { return _position; }
    void setPosition(const cocos2d::Vec2& pos) { _position = pos; }

    bool isFaceUp() const { return _faceUp; }
    void setFaceUp(bool up) { _faceUp = up; }

private:
    int _id;
    CardSuitType _suit;
    CardFaceType _face;
    cocos2d::Vec2 _position;
    bool _faceUp;
};

#endif