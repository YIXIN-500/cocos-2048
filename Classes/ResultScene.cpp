#include "ResultScene.h"
#include "HelloWorldScene.h"
#include "MainMenuScene.h"
#include "Theme.h"

#include <new>
#include <string>

cocos2d::Scene* ResultScene::createScene(int score, int maxTile,const std::string& title) {
    auto scene = new (std::nothrow) ResultScene();

    if (!scene) {
        return nullptr;
    }

    scene->score_ = score;
    scene->maxTile_ = maxTile;
    scene->title_ = title;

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

    Theme::addBackground(this);

    auto director = cocos2d::Director::getInstance();
    const auto size = director->getVisibleSize();
    const auto origin = director->getVisibleOrigin();
    const float centerX = origin.x + size.width / 2.0f;

    const float buttonWidth = size.width * 0.50f;
    const float buttonHeight = size.height * 0.075f;

    auto title = cocos2d::Label::createWithSystemFont(
        title_, Theme::Font, 56
    );

    auto scoreLabel = cocos2d::Label::createWithSystemFont(
        "Score: " + std::to_string(score_), Theme::Font, 36
    );

    auto tileLabel = cocos2d::Label::createWithSystemFont(
        "Max tile: " + std::to_string(maxTile_), Theme::Font, 36
    );

    if (!title || !scoreLabel || !tileLabel) {
        return false;
    }

    title->setColor(Theme::titleColor());
    scoreLabel->setColor(Theme::textColor());
    tileLabel->setColor(Theme::textColor());

    auto playAgain = Theme::createButton(
        "PLAY AGAIN", buttonWidth, buttonHeight, [director](cocos2d::Ref*) {
            if (auto scene = HelloWorld::createScene()) {
                director->replaceScene(scene);
            }
        }, true
    );

    auto mainMenu = Theme::createButton(
        "MAIN MENU", buttonWidth, buttonHeight, [director](cocos2d::Ref*) {
            if (auto scene = MainMenuScene::createScene()) {
                director->replaceScene(scene);
            }
        }
    );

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
