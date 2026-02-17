#ifndef __UNDO_MODEL_H__
#define __UNDO_MODEL_H__

#include "cocos2d.h"

enum class UndoType {
    NONE,
    REPLACE_TRAY,   // 备用牌移动到顶部
    MATCH           // 主牌匹配
};

struct UndoModel {
    UndoType type;
    int movedCardId;
    cocos2d::Vec2 oldPosition;
    cocos2d::Vec2 newPosition;
    int oldTopId;
    int newTopId;
    bool wasFaceUp;  // 记录移动前卡片是否翻开（用于盖牌回退）
};

#endif