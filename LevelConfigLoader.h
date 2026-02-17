#ifndef __LEVEL_CONFIG_LOADER_H__
#define __LEVEL_CONFIG_LOADER_H__

#include "cocos2d.h"
#include "configs/models/LevelConfig.h"

class LevelConfigLoader {
public:
    static LevelConfig load(const std::string& filename);
};

#endif