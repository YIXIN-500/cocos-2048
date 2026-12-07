#include "MainMenuScene.h"
#include "HelloWorldScene.h"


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

    auto title = cocos2d::Label::createWithSystemFont("2048", "Arial", 72);
    title->setPosition(
        origin.x + visibleSize.width / 2.0f,
        origin.y + visibleSize.height * 0.80f
    );
    addChild(title);

    auto newGameLabel = cocos2d::Label::createWithSystemFont("New Game", "Arial", 32);
    auto leaderboardLabel = cocos2d::Label::createWithSystemFont(
        "Leaderboard", "Arial", 32
    );
    auto leaderboard = cocos2d::MenuItemLabel::create(leaderboardLabel);
    leaderboard->setEnabled(false);
    auto newGame = cocos2d::MenuItemLabel::create(
        newGameLabel,
        [](cocos2d::Ref*) {
            cocos2d::Director::getInstance()->replaceScene(HelloWorld::createScene());
        }
    );

    auto quitLabel = cocos2d::Label::createWithSystemFont("Quit", "Arial", 32);
    auto quit = cocos2d::MenuItemLabel::create(
        quitLabel,
        [](cocos2d::Ref*) {
            cocos2d::Director::getInstance()->end();
        }
    );

    auto menu = cocos2d::Menu::create(newGame, leaderboard, quit, nullptr);
    menu->alignItemsVerticallyWithPadding(24.0f);
    menu->setPosition(
        origin.x + visibleSize.width / 2.0f,
        origin.y + visibleSize.height / 2.0f
    );
    addChild(menu);

    return true;
}
