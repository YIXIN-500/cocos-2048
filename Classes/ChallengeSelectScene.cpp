#include "ChallengeSelectScene.h"
#include "MainMenuScene.h"
#include "HelloWorldScene.h"
#include "Theme.h"
#include <string>

namespace {
    struct LevelInfo {
        int id;
        const char* name;
        int target;
        int moves;
    };

    static const LevelInfo kLevels[] = {
        { 1, "Warm-up", 128, 30 },
        { 2, "Pressure", 512, 50 }
    };

    static const int kLevelCount =
        sizeof(kLevels) / sizeof(kLevels[0]);
}

cocos2d::Scene* ChallengeSelectScene::createScene() {
    return ChallengeSelectScene::create();
}

bool ChallengeSelectScene::init() {
    if (!cocos2d::Scene::init()) {
        return false;
    }

    Theme::addBackground(this);

    auto director = cocos2d::Director::getInstance();
    const auto visibleSize = director->getVisibleSize();
    const auto origin = director->getVisibleOrigin();
    const float centerX = origin.x + visibleSize.width / 2.0f;

    auto title = cocos2d::Label::createWithSystemFont(
        "Challenge", Theme::Font, Theme::HeadingSize
    );

    if (!title) {
        return false;
    }

    title->setColor(Theme::titleColor());
    title->setPosition(centerX, origin.y + visibleSize.height * 0.85f);
    addChild(title);

    auto menu = cocos2d::Menu::create();

    if (!menu) {
        return false;
    }

    for (int i = 0; i < kLevelCount; ++i) {
        const auto& level = kLevels[i];

        std::string levelText =
            "Level " + std::to_string(level.id) + " - " + level.name +
            "\nTarget: " + std::to_string(level.target) +
            " | Moves: " + std::to_string(level.moves);

        auto label = cocos2d::Label::createWithSystemFont(
            levelText, Theme::Font, 28
        );

        if (!label) {
            return false;
        }

        label->setColor(Theme::textColor());

        auto item = cocos2d::MenuItemLabel::create(
            label, [director, levelId = level.id](cocos2d::Ref*) {
                if (auto scene = HelloWorld::createChallengeScene(levelId)) {
                    director->replaceScene(scene);
                }
            }
        );

        if (!item) {
            return false;
        }

        menu->addChild(item);
    }

    auto backLabel = cocos2d::Label::createWithSystemFont(
        "Back", Theme::Font, Theme::ButtonSize
    );

    if (!backLabel) {
        return false;
    }

    backLabel->setColor(Theme::textColor());

    auto back = cocos2d::MenuItemLabel::create(
        backLabel, [director](cocos2d::Ref*) {
            if (auto scene = MainMenuScene::createScene()) {
                director->replaceScene(scene);
            }
        }
    );

    if (!back) {
        return false;
    }

    menu->addChild(back);
    menu->alignItemsVerticallyWithPadding(28.0f);
    menu->setPosition(centerX, origin.y + visibleSize.height * 0.45f);
    addChild(menu);

    return true;
}
