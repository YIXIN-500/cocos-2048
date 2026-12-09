#include "ResultScene.h"
#include "HelloWorldScene.h"
#include "MainMenuScene.h"

#include <new>
#include <string>

cocos2d::Scene* ResultScene::createScene(int score, int maxTile) {
    auto scene = new (std::nothrow) ResultScene();
    if (!scene) {
        return nullptr;
    }

    scene->score_ = score;
    scene->maxTile_ = maxTile;

    if (!scene->init()) {
        delete scene;
        return nullptr;
    }

    scene->autorelease();
    return scene;
}

bool ResultScene::init() {
    if (!cocos2d::Scene::init()) {
        return false;
    }

    auto director = cocos2d::Director::getInstance();
    const auto size = director->getVisibleSize();
    const auto origin = director->getVisibleOrigin();
    const float centerX = origin.x + size.width / 2.0f;

    auto title = cocos2d::Label::createWithSystemFont("Game Over", "Arial", 56);
    auto scoreLabel = cocos2d::Label::createWithSystemFont(
        "Score: " + std::to_string(score_), "Arial", 36
    );
    auto tileLabel = cocos2d::Label::createWithSystemFont(
        "Max tile: " + std::to_string(maxTile_), "Arial", 36
    );
    auto playAgainLabel = cocos2d::Label::createWithSystemFont("Play Again", "Arial", 28);
    auto mainMenuLabel = cocos2d::Label::createWithSystemFont("Main Menu", "Arial", 28);

    if (!title || !scoreLabel || !tileLabel || !playAgainLabel || !mainMenuLabel) {
        return false;
    }

    auto playAgain = cocos2d::MenuItemLabel::create(playAgainLabel, [director](cocos2d::Ref*) {
        if (auto scene = HelloWorld::createScene()) {
            director->replaceScene(scene);
        }
        });

    auto mainMenu = cocos2d::MenuItemLabel::create(mainMenuLabel, [director](cocos2d::Ref*) {
        if (auto scene = MainMenuScene::createScene()) {
            director->replaceScene(scene);
        }
        });

    if (!playAgain || !mainMenu) {
        return false;
    }

    auto menu = cocos2d::Menu::create(playAgain, mainMenu, nullptr);
    if (!menu) {
        return false;
    }

    title->setPosition(centerX, origin.y + size.height * 0.80f);
    scoreLabel->setPosition(centerX, origin.y + size.height * 0.60f);
    tileLabel->setPosition(centerX, origin.y + size.height * 0.50f);
    addChild(title);
    addChild(scoreLabel);
    addChild(tileLabel);

    menu->alignItemsVerticallyWithPadding(16.0f);
    menu->setPosition(centerX, origin.y + size.height * 0.26f);
    addChild(menu);

    return true;
}
