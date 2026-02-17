#ifndef __LEVEL_CONFIG_H__
#define __LEVEL_CONFIG_H__

#include "cocos2d.h"
#include <vector>

struct CardConfig {
    int face;       // 0~12 (ACE~KING)
    int suit;       // 0~3 (CLUBS,DIAMONDS,HEARTS,SPADES)
    cocos2d::Vec2 position; // 位置
};

class LevelConfig {
public:
    std::vector<CardConfig> playfieldCards;
    std::vector<CardConfig> stackCards; // 备用牌堆，位置均为(0,0)，加载时需设置具体位置
};

#endif