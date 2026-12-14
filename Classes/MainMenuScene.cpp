#include "MainMenuScene.h"
#include "HelloWorldScene.h"
#include "LeaderboardScene.h"
#include "SaveSystem.h"


cocos2d::Scene* MainMenuScene::createScene() {
    return MainMenuScene::create();
}

bool MainMenuScene::init() {
    if (!cocos2d::Scene::init()) {
        return false;
    }

    auto director = cocos2d::Director::getInstance();
    const auto visibleSize = director->getVisibleSize();
    const auto origin = director->getVisibleOrigin();
    const float centerX = origin.x + visibleSize.width / 2.0f;

    auto title = cocos2d::Label::createWithSystemFont("2048", "Arial", 72);
    auto newGameLabel = cocos2d::Label::createWithSystemFont("New Game", "Arial", 32);
    auto leaderboardLabel = cocos2d::Label::createWithSystemFont("Leaderboard", "Arial", 32);
    auto quitLabel = cocos2d::Label::createWithSystemFont("Quit", "Arial", 32);

    if (!title || !newGameLabel || !leaderboardLabel || !quitLabel) {
        return false;
    }

    title->setPosition(centerX, origin.y + visibleSize.height * 0.80f);
    addChild(title);

    auto newGame = cocos2d::MenuItemLabel::create(newGameLabel, [director](cocos2d::Ref*) {
        core::SaveSystem::deleteSave();

        if (auto scene = HelloWorld::createScene()) {
            director->replaceScene(scene);
        }
        });

    auto leaderboard = cocos2d::MenuItemLabel::create(leaderboardLabel, [director](cocos2d::Ref*) {
        if (auto scene = LeaderboardScene::createScene()) {
            director->replaceScene(scene);
        }
    });

    auto quit = cocos2d::MenuItemLabel::create(quitLabel, [director](cocos2d::Ref*) {
        director->end();
    });

    if (!newGame || !leaderboard || !quit) {
        return false;
    }

    auto menu = cocos2d::Menu::create(newGame, leaderboard, quit, nullptr);
    if (!menu) {
        return false;
    }

    menu->alignItemsVerticallyWithPadding(24.0f);
    menu->setPosition(centerX, origin.y + visibleSize.height / 2.0f);
    addChild(menu);

    return true;
}
