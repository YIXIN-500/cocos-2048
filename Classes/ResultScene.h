#pragma once

#include "cocos2d.h"
#include <string>

class ResultScene : public cocos2d::Scene {
public:
    static cocos2d::Scene* createScene(int score, int maxTile, const std::string& title = "Game Over");
    bool init() override;

private:
    int score_ = 0;
    int maxTile_ = 0;
    std::string title_ = "Game Over";
};
