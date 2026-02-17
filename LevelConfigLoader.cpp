#include "LevelConfigLoader.h"
#include "cocos2d.h"
#include <windows.h> // 用于消息框

USING_NS_CC;

LevelConfig LevelConfigLoader::load(const std::string& filename) {
    LevelConfig config;

    // 使用绝对路径（请根据你的实际路径修改！）
    std::string absolutePath = "D:/zk/pokerGame/proj.win32/Debug.win32/level1.json";

    // 检查文件是否存在（使用 Windows API）
    if (GetFileAttributesA(absolutePath.c_str()) == INVALID_FILE_ATTRIBUTES) {
        char msg[256];
        sprintf(msg, "File does NOT exist at:\n%s", absolutePath.c_str());
        MessageBoxA(NULL, msg, "File Check", MB_OK);
        return config;
    }
    else {
        MessageBoxA(NULL, "File exists!", "File Check", MB_OK);
    }

    // 尝试加载
    auto value = FileUtils::getInstance()->getValueMapFromFile(absolutePath);
    if (value.empty()) {
        MessageBoxA(NULL, "File exists but getValueMapFromFile returned empty!", "Parse Error", MB_OK);
        return config;
    }

    // 解析 Playfield
    auto it = value.find("Playfield");
    if (it != value.end() && it->second.getType() == Value::Type::VECTOR) {
        auto playfieldArray = it->second.asValueVector();
        for (auto& item : playfieldArray) {
            if (item.getType() != Value::Type::MAP) continue;
            auto map = item.asValueMap();
            CardConfig cc;
            cc.face = map["CardFace"].asInt();
            cc.suit = map["CardSuit"].asInt();
            auto posMap = map["Position"].asValueMap();
            cc.position = Vec2(posMap["x"].asFloat(), posMap["y"].asFloat());
            config.playfieldCards.push_back(cc);
        }
    }

    // 解析 Stack
    it = value.find("Stack");
    if (it != value.end() && it->second.getType() == Value::Type::VECTOR) {
        auto stackArray = it->second.asValueVector();
        for (auto& item : stackArray) {
            if (item.getType() != Value::Type::MAP) continue;
            auto map = item.asValueMap();
            CardConfig cc;
            cc.face = map["CardFace"].asInt();
            cc.suit = map["CardSuit"].asInt();
            cc.position = Vec2::ZERO;
            config.stackCards.push_back(cc);
        }
    }

    // 显示加载结果
    char result[256];
    sprintf(result, "Loaded: Playfield=%zu, Stack=%zu", config.playfieldCards.size(), config.stackCards.size());
    MessageBoxA(NULL, result, "Load Result", MB_OK);

    return config;
}