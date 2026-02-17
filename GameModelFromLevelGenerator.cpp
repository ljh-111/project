#include "services/GameModelFromLevelGenerator.h"
#include "models/CardModel.h"
#include "cocos2d.h"
#include <memory>
#include <vector>

USING_NS_CC;

// 根据关卡配置生成游戏模型（原有功能，暂未使用）
std::unique_ptr<GameModel> GameModelFromLevelGenerator::generate(const LevelConfig& config) {
    auto model = std::make_unique<GameModel>();
    int nextId = 0;

    for (const auto& cc : config.playfieldCards) {
        CardSuitType suit = static_cast<CardSuitType>(cc.suit);
        CardFaceType face = static_cast<CardFaceType>(cc.face);
        auto card = std::make_unique<CardModel>(nextId++, suit, face, cc.position);
        card->setFaceUp(true);
        model->addCard(std::move(card));
    }

    Vec2 stackPos(540, 300);
    std::vector<int> stackIds;
    for (const auto& cc : config.stackCards) {
        CardSuitType suit = static_cast<CardSuitType>(cc.suit);
        CardFaceType face = static_cast<CardFaceType>(cc.face);
        auto card = std::make_unique<CardModel>(nextId++, suit, face, stackPos);
        card->setFaceUp(false);   // 备用牌初始为盖牌
        int id = card->getId();
        model->addCard(std::move(card));
        stackIds.push_back(id);
    }
    model->setStackCards(stackIds);

    if (!stackIds.empty()) {
        model->setTopTrayCardId(stackIds[0]);
    }
    else if (!config.playfieldCards.empty()) {
        model->setTopTrayCardId(0);
    }

    return model;
}

// 生成测试数据（主牌区翻开，备用牌盖牌且位置错开）
std::unique_ptr<GameModel> GameModelFromLevelGenerator::createTestModel() {
    auto model = std::make_unique<GameModel>();
    int nextId = 0;

    struct TempCard {
        int face;
        int suit;
        Vec2 pos;
    };

    // 主牌区卡片（翻开，位置错开）
    std::vector<TempCard> playfieldCards = {
        {1, 0, Vec2(100, 950)}, // 梅花K
        {6,  0, Vec2(250, 1000)}, // 梅花3
        {2,  1, Vec2(400, 1050)}, // 方块3
        {5,  2, Vec2(550, 1050)}, // 梅花3
        {2,  2, Vec2(700, 1000)}, // 梅花3
        {1,  3, Vec2(850, 950)}   // 黑桃2
    };

    for (const auto& tc : playfieldCards) {
        CardSuitType suit = static_cast<CardSuitType>(tc.suit);
        CardFaceType face = static_cast<CardFaceType>(tc.face);
        auto card = std::make_unique<CardModel>(nextId++, suit, face, tc.pos);
        card->setFaceUp(true);
        model->addCard(std::move(card));
    }

    // 手牌区顶部牌（翻开，单独放在上方）
    Vec2 topPos(540, 1600);
    auto topCard = std::make_unique<CardModel>(nextId++, CST_HEARTS, CFT_FOUR, topPos);
    topCard->setFaceUp(true);
    int topId = topCard->getId();
    model->addCard(std::move(topCard));
    model->setTopTrayCardId(topId);

    // 备用牌堆（3张，初始为盖牌，位置稍微错开）
    std::vector<TempCard> stackCards = {
        {0, 1, Vec2(300, 300)},   // 方块A
        {3, 2, Vec2(500, 280)},   // 红桃4
        {4, 3, Vec2(700, 320)}    // 黑桃5
    };
    std::vector<int> stackIds;
    for (const auto& tc : stackCards) {
        CardSuitType suit = static_cast<CardSuitType>(tc.suit);
        CardFaceType face = static_cast<CardFaceType>(tc.face);
        auto card = std::make_unique<CardModel>(nextId++, suit, face, tc.pos);
        card->setFaceUp(false);   // 关键：设为盖牌
        int id = card->getId();
        model->addCard(std::move(card));
        stackIds.push_back(id);
    }
    model->setStackCards(stackIds);

    return model;
}