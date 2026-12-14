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
    auto continueLabel = cocos2d::Label::createWithSystemFont("Continue", "Arial", 32);
    auto newGameLabel = cocos2d::Label::createWithSystemFont("New Game", "Arial", 32);
    auto challengeLabel = cocos2d::Label::createWithSystemFont("Challenge", "Arial", 32);
    auto customModeLabel = cocos2d::Label::createWithSystemFont("Custom Mode", "Arial", 32);
    auto leaderboardLabel = cocos2d::Label::createWithSystemFont("Leaderboard", "Arial", 32);
    auto settingsLabel = cocos2d::Label::createWithSystemFont("Settings", "Arial", 32);
    auto quitLabel = cocos2d::Label::createWithSystemFont("Quit", "Arial", 32);

    if (!title || !continueLabel || !newGameLabel || !challengeLabel ||
        !customModeLabel || !leaderboardLabel || !settingsLabel || !quitLabel) {
        return false;
    }

    title->setPosition(centerX, origin.y + visibleSize.height * 0.85f);
    addChild(title);

    auto continueGame = cocos2d::MenuItemLabel::create(continueLabel, [director](cocos2d::Ref*) {
        if (auto scene = HelloWorld::createScene()) {
            director->replaceScene(scene);
        }
        });

    auto newGame = cocos2d::MenuItemLabel::create(newGameLabel, [director](cocos2d::Ref*) {
        core::SaveSystem::deleteSave();

        if (auto scene = HelloWorld::createScene()) {
            director->replaceScene(scene);
        }
        });

    auto challenge = cocos2d::MenuItemLabel::create(challengeLabel);
    auto customMode = cocos2d::MenuItemLabel::create(customModeLabel);

    auto leaderboard = cocos2d::MenuItemLabel::create(leaderboardLabel, [director](cocos2d::Ref*) {
        if (auto scene = LeaderboardScene::createScene()) {
            director->replaceScene(scene);
        }
        });

    auto settings = cocos2d::MenuItemLabel::create(settingsLabel);

    auto quit = cocos2d::MenuItemLabel::create(quitLabel, [director](cocos2d::Ref*) {
        director->end();
        });

    if (!continueGame || !newGame || !challenge || !customMode ||
        !leaderboard || !settings || !quit) {
        return false;
    }

    continueGame->setEnabled(core::SaveSystem::hasSave());
    challenge->setEnabled(false);
    customMode->setEnabled(false);
    settings->setEnabled(false);

    auto menu = cocos2d::Menu::create(
        continueGame,
        newGame,
        challenge,
        customMode,
        leaderboard,
        settings,
        quit,
        nullptr
    );

    if (!menu) {
        return false;
    }

    menu->alignItemsVerticallyWithPadding(12.0f);
    menu->setPosition(centerX, origin.y + visibleSize.height * 0.42f);
    addChild(menu);

    return true;
}
