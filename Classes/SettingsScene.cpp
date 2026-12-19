#include "SettingsScene.h"
#include "MainMenuScene.h"
#include "Theme.h"
#include "platform/desktop/CCGLViewImpl-desktop.h"
#include <algorithm>
#include <string>
#include "GameAudio.h"

namespace {
    const std::string kSecret = "2048";              // 密码
    const char* const kDefaultMusic = "bgm_v1.mp3";  // 默认 BGM
    const char* const kEggMusic = "bgm_egg.mp3";     // 彩蛋 BGM

    std::string s_input;        // 密码缓冲
    bool s_unlocked = false;    // 本次运行是否已解锁
    bool s_eggPlaying = false;  // 当前是否在放彩蛋 BGM
}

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

    auto view = static_cast<cocos2d::GLViewImpl*>(director->getOpenGLView());

    fullscreenLabel->setString(
        view->isFullscreen() ? "Fullscreen: On" : "Fullscreen: Off"
    );

    auto fullscreen = cocos2d::MenuItemLabel::create(
        fullscreenLabel, [view, director, preferences](cocos2d::Ref*) {
            if (view->isFullscreen()) {
                view->setWindowed(960, 640);
            }
            else {
                view->setFullscreen();
            }

            preferences->setBoolForKey("fullscreen", view->isFullscreen());
            preferences->flush();

            // Recalculate the Settings layout for the new window size.
            if (auto scene = SettingsScene::createScene()) {
                director->replaceScene(scene);
            }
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

    // ===== 彩蛋 =====
    s_input.clear();

    auto eggLabel = cocos2d::Label::createWithSystemFont(
        s_eggPlaying ? "Stop Egg" : "Play Egg",
        Theme::Font, Theme::ButtonSize
    );
    if (!eggLabel) {
        return false;
    }
    eggLabel->setColor(Theme::textColor());

    eggItem_ = cocos2d::MenuItemLabel::create(
        eggLabel, [this](cocos2d::Ref*) { toggleEgg(); }
    );
    if (!eggItem_) {
        return false;
    }
    eggItem_->setVisible(s_unlocked);

    auto eggMenu = cocos2d::Menu::create(eggItem_, nullptr);
    if (!eggMenu) {
        return false;
    }
    eggMenu->setPosition(centerX, origin.y + visibleSize.height * 0.16f);
    addChild(eggMenu);

    auto keyListener = cocos2d::EventListenerKeyboard::create();
    keyListener->onKeyPressed = [this](cocos2d::EventKeyboard::KeyCode code,
        cocos2d::Event*) {
            if (s_unlocked) {
                return;                     // 已解锁，不再响应
            }

            char ch = 0;
            if (code >= cocos2d::EventKeyboard::KeyCode::KEY_0 &&
                code <= cocos2d::EventKeyboard::KeyCode::KEY_9) {
                ch = '0' + (static_cast<int>(code)
                    - static_cast<int>(cocos2d::EventKeyboard::KeyCode::KEY_0));
            }
            if (ch == 0) {
                return;
            }

            s_input += ch;
            if (s_input.size() > kSecret.size()) {
                s_input.erase(0, s_input.size() - kSecret.size());
            }

            if (s_input == kSecret) {
                s_input.clear();
                s_unlocked = true;
                eggItem_->setVisible(true);
            }
        };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(keyListener, this);


    return true;
}

void SettingsScene::toggleEgg() {
    if (!s_unlocked) {
        return;
    }

    int volume = cocos2d::UserDefault::getInstance()->getIntegerForKey("volume", 50);
    float v = volume / 100.0f;

    auto label = static_cast<cocos2d::Label*>(eggItem_->getLabel());

    if (s_eggPlaying) {
        GameAudio::playMusic(kDefaultMusic, v);
        s_eggPlaying = false;
        label->setString("Play Egg");
    }
    else {
        GameAudio::playMusic(kEggMusic, v);
        s_eggPlaying = true;
        label->setString("Stop Egg");
    }
}
