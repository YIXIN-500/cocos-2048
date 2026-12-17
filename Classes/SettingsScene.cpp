#include "SettingsScene.h"
#include "MainMenuScene.h"
#include "Theme.h"
#include <algorithm>
#include <string>
#include "GameAudio.h"

cocos2d::Scene* SettingsScene::createScene() {
    return SettingsScene::create();
}

bool SettingsScene::init() {
    if (!cocos2d::Scene::init()) {
        return false;
    }

    Theme::addBackground(this);

    auto director = cocos2d::Director::getInstance();
    auto visibleSize = director->getVisibleSize();
    auto origin = director->getVisibleOrigin();
    auto preferences = cocos2d::UserDefault::getInstance();

    const float centerX = origin.x + visibleSize.width / 2.0f;
    const float sliderY = origin.y + visibleSize.height * 0.58f;
    const float sliderWidth = visibleSize.width * 0.50f;
    const float sliderLeft = centerX - sliderWidth / 2.0f;

    auto title = cocos2d::Label::createWithSystemFont(
        "Settings", Theme::Font, Theme::HeadingSize
    );

    auto volumeLabel = cocos2d::Label::createWithSystemFont(
        "", Theme::Font, 28
    );

    auto volumeSlider = cocos2d::DrawNode::create();

    auto fullscreenLabel = cocos2d::Label::createWithSystemFont(
        "", Theme::Font, 28
    );

    auto themeLabel = cocos2d::Label::createWithSystemFont(
        Theme::isPastel() ? "Theme: Pastel" : "Theme: Cinematic",
        Theme::Font, 28
    );

    auto backLabel = cocos2d::Label::createWithSystemFont(
        "Back", Theme::Font, Theme::ButtonSize
    );

    if (!title || !volumeLabel || !volumeSlider ||
        !fullscreenLabel || !themeLabel || !backLabel) {
        return false;
    }

    title->setColor(Theme::titleColor());
    volumeLabel->setColor(Theme::textColor());
    fullscreenLabel->setColor(Theme::textColor());
    themeLabel->setColor(Theme::textColor());
    backLabel->setColor(Theme::textColor());

    title->setPosition(centerX, origin.y + visibleSize.height * 0.85f);
    addChild(title);

    volumeLabel->setPosition(centerX, origin.y + visibleSize.height * 0.68f);
    addChild(volumeLabel);
    addChild(volumeSlider);

    auto updateVolume = [=](int value) {
        value = std::max(0, std::min(value, 100));

        preferences->setIntegerForKey("volume", value);

        GameAudio::setVolume(value / 100.0f);

        volumeLabel->setString("Volume: " + std::to_string(value) + "%");

        float knobX = sliderLeft + sliderWidth * value / 100.0f;

        volumeSlider->clear();

        volumeSlider->drawSegment(
            cocos2d::Vec2(sliderLeft, sliderY),
            cocos2d::Vec2(sliderLeft + sliderWidth, sliderY),
            4.0f,
            cocos2d::Color4F(Theme::emptyTileColor())
        );

        volumeSlider->drawSegment(
            cocos2d::Vec2(sliderLeft, sliderY),
            cocos2d::Vec2(knobX, sliderY),
            4.0f,
            cocos2d::Color4F(Theme::titleColor())
        );

        volumeSlider->drawDot(
            cocos2d::Vec2(knobX, sliderY),
            10.0f,
            cocos2d::Color4F(Theme::titleColor())
        );
        };

    updateVolume(preferences->getIntegerForKey("volume", 50));

    auto listener = cocos2d::EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);

    listener->onTouchBegan = [=](cocos2d::Touch* touch, cocos2d::Event*) {
        auto position = touch->getLocation();

        cocos2d::Rect sliderArea(
            sliderLeft - 15.0f,
            sliderY - 20.0f,
            sliderWidth + 30.0f,
            40.0f
        );

        if (!sliderArea.containsPoint(position)) {
            return false;
        }

        updateVolume(static_cast<int>(
            (position.x - sliderLeft) / sliderWidth * 100.0f
            ));

        return true;
        };

    listener->onTouchMoved = [=](cocos2d::Touch* touch, cocos2d::Event*) {
        updateVolume(static_cast<int>(
            (touch->getLocation().x - sliderLeft) / sliderWidth * 100.0f
            ));
        };

    listener->onTouchEnded = [preferences](cocos2d::Touch*, cocos2d::Event*) {
        preferences->flush();
        };

    getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, this);

    fullscreenLabel->setString(
        preferences->getBoolForKey("fullscreen", false)
        ? "Fullscreen: On"
        : "Fullscreen: Off"
    );

    auto fullscreen = cocos2d::MenuItemLabel::create(
        fullscreenLabel, [=](cocos2d::Ref*) {
            bool enabled = !preferences->getBoolForKey("fullscreen", false);

            preferences->setBoolForKey("fullscreen", enabled);

            fullscreenLabel->setString(
                enabled ? "Fullscreen: On" : "Fullscreen: Off"
            );

            preferences->flush();
        }
    );

    auto themeOption = cocos2d::MenuItemLabel::create(
        themeLabel, [director](cocos2d::Ref*) {
            Theme::setPastel(!Theme::isPastel());

            if (auto scene = SettingsScene::createScene()) {
                director->replaceScene(scene);
            }
        }
    );

    auto back = cocos2d::MenuItemLabel::create(
        backLabel, [=](cocos2d::Ref*) {
            preferences->flush();

            if (auto scene = MainMenuScene::createScene()) {
                director->replaceScene(scene);
            }
        }
    );

    if (!fullscreen || !themeOption || !back) {
        return false;
    }

    auto menu = cocos2d::Menu::create(
        fullscreen,
        themeOption,
        back,
        nullptr
    );

    if (!menu) {
        return false;
    }

    menu->alignItemsVerticallyWithPadding(18.0f);
    menu->setPosition(centerX, origin.y + visibleSize.height * 0.30f);
    addChild(menu);

    return true;
}
