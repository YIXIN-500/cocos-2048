#pragma once

#include "cocos2d.h"

class ResultScene : public cocos2d::Scene {
public:
    static cocos2d::Scene* createScene(int score, int maxTile);
    bool init() override;

private:
    int score_ = 0;
    int maxTile_ = 0;
};
