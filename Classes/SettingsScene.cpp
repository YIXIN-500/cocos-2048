#include "SettingsScene.h"
#include "MainMenuScene.h"
#include <algorithm>
#include <string>

cocos2d::Scene* SettingsScene::createScene() {
    return SettingsScene::create();
}

bool SettingsScene::init() {
    if (!cocos2d::Scene::init()) {
        return false;
    }

    auto director = cocos2d::Director::getInstance();
    auto visibleSize = director->getVisibleSize();
    auto origin = director->getVisibleOrigin();
    auto preferences = cocos2d::UserDefault::getInstance();

    const float centerX = origin.x + visibleSize.width / 2.0f;
    const float sliderY = origin.y + visibleSize.height * 0.58f;
    const float sliderWidth = visibleSize.width * 0.50f;
    const float sliderLeft = centerX - sliderWidth / 2.0f;

    auto title = cocos2d::Label::createWithSystemFont("Settings", "Arial", 48);
    auto volumeLabel = cocos2d::Label::createWithSystemFont("", "Arial", 28);
    auto volumeSlider = cocos2d::DrawNode::create();
    auto fullscreenLabel = cocos2d::Label::createWithSystemFont("", "Arial", 28);
    auto backLabel = cocos2d::Label::createWithSystemFont("Back", "Arial", 32);

    if (!title || !volumeLabel || !volumeSlider || !fullscreenLabel || !backLabel) {
        return false;
    }

    title->setPosition(centerX, origin.y + visibleSize.height * 0.85f);
    addChild(title);

    volumeLabel->setPosition(centerX, origin.y + visibleSize.height * 0.68f);
    addChild(volumeLabel);
    addChild(volumeSlider);

    auto updateVolume = [=](int value) {
        value = std::max(0, std::min(value, 100));
        preferences->setIntegerForKey("volume", value);
        volumeLabel->setString("Volume: " + std::to_string(value) + "%");

        float knobX = sliderLeft + sliderWidth * value / 100.0f;

        volumeSlider->clear();

        volumeSlider->drawSegment(
            cocos2d::Vec2(sliderLeft, sliderY),
            cocos2d::Vec2(sliderLeft + sliderWidth, sliderY),
            4.0f,
            cocos2d::Color4F(0.4f, 0.4f, 0.4f, 1.0f)
        );

        volumeSlider->drawSegment(
            cocos2d::Vec2(sliderLeft, sliderY),
            cocos2d::Vec2(knobX, sliderY),
            4.0f,
            cocos2d::Color4F::WHITE
        );

        volumeSlider->drawDot(
            cocos2d::Vec2(knobX, sliderY),
            10.0f,
            cocos2d::Color4F::WHITE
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

    getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, this);

    fullscreenLabel->setString(
        preferences->getBoolForKey("fullscreen", false)
        ? "Fullscreen: On"
        : "Fullscreen: Off"
    );

    auto fullscreen = cocos2d::MenuItemLabel::create(fullscreenLabel, [=](cocos2d::Ref*) {
        bool enabled = !preferences->getBoolForKey("fullscreen", false);

        preferences->setBoolForKey("fullscreen", enabled);

        fullscreenLabel->setString(
            enabled ? "Fullscreen: On" : "Fullscreen: Off"
        );

        preferences->flush();
        });

    auto back = cocos2d::MenuItemLabel::create(backLabel, [=](cocos2d::Ref*) {
        preferences->flush();

        if (auto scene = MainMenuScene::createScene()) {
            director->replaceScene(scene);
        }
        });

    if (!fullscreen || !back) {
        return false;
    }

    auto menu = cocos2d::Menu::create(fullscreen, back, nullptr);

    if (!menu) {
        return false;
    }

    menu->alignItemsVerticallyWithPadding(32.0f);
    menu->setPosition(centerX, origin.y + visibleSize.height * 0.30f);
    addChild(menu);

    return true;
}
