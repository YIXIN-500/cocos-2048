#include "MainMenuScene.h"
#include "HelloWorldScene.h"
#include "LeaderboardScene.h"
#include "SaveSystem.h"
#include "ChallengeSelectScene.h"
#include "SettingsScene.h"
#include "Theme.h"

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

    const float buttonWidth = visibleSize.width * 0.60f;
    const float buttonHeight = visibleSize.height * 0.075f;

    Theme::addBackground(this);

    auto title = cocos2d::Label::createWithSystemFont(
        "2 0 4 8", Theme::Font, Theme::TitleSize
    );

    if (!title) {
        return false;
    }

    title->setColor(Theme::AmberOrange);
    title->setPosition(centerX, origin.y + visibleSize.height * 0.85f);
    addChild(title);

    auto continueGame = Theme::createButton(
        "CONTINUE", buttonWidth, buttonHeight, [director](cocos2d::Ref*) {
            if (auto scene = HelloWorld::createScene()) {
                director->replaceScene(scene);
            }
        }
    );

    auto newGame = Theme::createButton(
        "NEW GAME", buttonWidth, buttonHeight, [director](cocos2d::Ref*) {
            core::SaveSystem::deleteSave();

            if (auto scene = HelloWorld::createScene()) {
                director->replaceScene(scene);
            }
        }, true
    );

    auto challenge = Theme::createButton(
        "CHALLENGE", buttonWidth, buttonHeight, [director](cocos2d::Ref*) {
            if (auto scene = ChallengeSelectScene::createScene()) {
                director->replaceScene(scene);
            }
        }
    );

    auto leaderboard = Theme::createButton(
        "LEADERBOARD", buttonWidth, buttonHeight, [director](cocos2d::Ref*) {
            if (auto scene = LeaderboardScene::createScene()) {
                director->replaceScene(scene);
            }
        }
    );

    auto settings = Theme::createButton(
        "SETTINGS", buttonWidth, buttonHeight, [director](cocos2d::Ref*) {
            if (auto scene = SettingsScene::createScene()) {
                director->replaceScene(scene);
            }
        }
    );

    auto quit = Theme::createButton(
        "QUIT", buttonWidth, buttonHeight, [director](cocos2d::Ref*) {
            director->end();
        }
    );

    if (!continueGame || !newGame || !challenge ||
        !leaderboard || !settings || !quit) {
        return false;
    }

    continueGame->setEnabled(core::SaveSystem::hasSave());

    auto menu = cocos2d::Menu::create(
        continueGame,
        newGame,
        challenge,
        leaderboard,
        settings,
        quit,
        nullptr
    );

    if (!menu) {
        return false;
    }

    menu->alignItemsVerticallyWithPadding(visibleSize.height * 0.015f);
    menu->setPosition(centerX, origin.y + visibleSize.height * 0.40f);
    addChild(menu);

    return true;
}
