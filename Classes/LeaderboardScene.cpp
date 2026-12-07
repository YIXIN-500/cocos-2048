#include "LeaderboardScene.h"
#include "MainMenuScene.h"
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace {
    struct ScoreEntry {
        int score;
        int maxTile;
        std::string date;
    };

    std::vector<ScoreEntry> loadScores() {
        return {
            { 5120, 512, "2026-12-08" },
            { 12840, 2048, "2026-12-10" },
            { 2400, 256, "2026-12-07" },
            { 9860, 1024, "2026-12-09" },
            { 760, 128, "2026-12-06" }
        };
    }
}

cocos2d::Scene* LeaderboardScene::createScene() {
    return LeaderboardScene::create();
}

bool LeaderboardScene::init() {
    if (!cocos2d::Scene::init()) {
        return false;
    }

    auto director = cocos2d::Director::getInstance();
    const auto visibleSize = director->getVisibleSize();
    const auto origin = director->getVisibleOrigin();
    const float centerX = origin.x + visibleSize.width / 2.0f;

    auto title = cocos2d::Label::createWithSystemFont("Leaderboard", "Arial", 48);
    title->setPosition(centerX, origin.y + visibleSize.height * 0.85f);
    addChild(title);

    auto scores = loadScores();
    std::sort(scores.begin(), scores.end(), [](const ScoreEntry& left, const ScoreEntry& right) {
        return left.score > right.score;
        });

    if (scores.empty()) {
        auto message = cocos2d::Label::createWithSystemFont("No records yet", "Arial", 24);
        if (!message) {
            return false;
        }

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

        auto row = cocos2d::Label::createWithSystemFont(text.str(), "Consolas", 24);
        if (!row) {
            return false;
        }

        const float rowY = 0.70f - static_cast<float>(i) * 0.052f;
        row->setPosition(centerX, origin.y + visibleSize.height * rowY);
        addChild(row);
    }

    auto backLabel = cocos2d::Label::createWithSystemFont("Back", "Arial", 32);
    auto back = cocos2d::MenuItemLabel::create(backLabel, [](cocos2d::Ref*) {
        cocos2d::Director::getInstance()->replaceScene(MainMenuScene::createScene());
        });

    auto menu = cocos2d::Menu::create(back, nullptr);
    menu->setPosition(centerX, origin.y + visibleSize.height * 0.12f);
    addChild(menu);

    return true;
}
