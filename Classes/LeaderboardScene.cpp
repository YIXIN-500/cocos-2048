#include "LeaderboardScene.h"
#include "MainMenuScene.h"
#include "SaveSystem.h"
#include "Theme.h"
#include <iomanip>
#include <sstream>
#include <string>

cocos2d::Scene* LeaderboardScene::createScene() {
    return LeaderboardScene::create();
}

bool LeaderboardScene::init() {
    if (!cocos2d::Scene::init()) {
        return false;
    }

    Theme::addBackground(this);

    auto director = cocos2d::Director::getInstance();
    const auto visibleSize = director->getVisibleSize();
    const auto origin = director->getVisibleOrigin();
    const float centerX = origin.x + visibleSize.width / 2.0f;

    auto title = cocos2d::Label::createWithSystemFont(
        "Leaderboard", Theme::Font, Theme::HeadingSize
    );

    if (!title) {
        return false;
    }

    title->setColor(Theme::titleColor());
    title->setPosition(centerX, origin.y + visibleSize.height * 0.85f);
    addChild(title);

    auto scores = core::SaveSystem::loadScores();

    if (scores.empty()) {
        auto message = cocos2d::Label::createWithSystemFont(
            "No records yet", Theme::Font, Theme::BodySize
        );

        if (!message) {
            return false;
        }

        message->setColor(Theme::textColor());
        message->setPosition(centerX, origin.y + visibleSize.height * 0.50f);
        addChild(message);
    }

    for (std::size_t i = 0; i < scores.size() && i < 10; ++i) {
        const auto& entry = scores[i];

        std::ostringstream text;
        text << '#' << std::left << std::setw(3) << (i + 1)
            << std::right << std::setw(7) << entry.score
            << "   tile " << std::setw(4) << entry.maxTile
            << "   " << entry.date;

        auto row = cocos2d::Label::createWithSystemFont(
            text.str(), "Consolas", 24
        );

        if (!row) {
            return false;
        }

        row->setColor(Theme::textColor());

        const float rowY = 0.70f - static_cast<float>(i) * 0.052f;
        row->setPosition(centerX, origin.y + visibleSize.height * rowY);
        addChild(row);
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

    auto menu = cocos2d::Menu::create(back, nullptr);

    if (!menu) {
        return false;
    }

    menu->setPosition(centerX, origin.y + visibleSize.height * 0.12f);
    addChild(menu);

    return true;
}
