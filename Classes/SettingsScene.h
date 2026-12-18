#pragma once

#include "cocos2d.h"

class SettingsScene : public cocos2d::Scene {
public:
    static cocos2d::Scene* createScene();
    virtual bool init() override;

    CREATE_FUNC(SettingsScene);

private:
    cocos2d::MenuItemLabel* eggItem_ = nullptr;
    void toggleEgg();
};
