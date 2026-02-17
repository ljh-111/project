#ifndef __GAME_MODEL_FROM_LEVEL_GENERATOR_H__
#define __GAME_MODEL_FROM_LEVEL_GENERATOR_H__

#include "models/GameModel.h"
#include "configs/models/LevelConfig.h"
#include <memory>

class GameModelFromLevelGenerator {
public:
    static std::unique_ptr<GameModel> generate(const LevelConfig& config);
    static std::unique_ptr<GameModel> createTestModel(); // 静态方法，用于生成测试数据
};

#endif