#ifndef __GAME_MODEL_H__
#define __GAME_MODEL_H__

#include "CardModel.h"
#include <vector>
#include <memory>

class GameModel {
public:
    void addCard(std::unique_ptr<CardModel> card);
    CardModel* getCardById(int id);
    const std::vector<std::unique_ptr<CardModel>>& getAllCards() const { return _cards; }
    
    // 手牌区顶部牌ID
    void setTopTrayCardId(int id) { _topTrayCardId = id; }
    int getTopTrayCardId() const { return _topTrayCardId; }
    
    // 备用牌堆
    void setStackCards(const std::vector<int>& ids) { _stackCardIds = ids; }
    const std::vector<int>& getStackCardIds() const { return _stackCardIds; }
    
private:
    std::vector<std::unique_ptr<CardModel>> _cards;
    int _topTrayCardId = -1;
    std::vector<int> _stackCardIds;
};

#endif