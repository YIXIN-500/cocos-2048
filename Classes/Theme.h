#pragma once

#include "cocos2d.h"
#include <string>

namespace Theme {
    const cocos2d::Color3B CrimsonRed(163, 5, 2);
    const cocos2d::Color3B AmberOrange(247, 139, 4);
    const cocos2d::Color3B DarkUmber(43, 23, 24);
    const cocos2d::Color3B DeepTeal(21, 58, 66);
    const cocos2d::Color3B CyanTeal(2, 127, 147);

    const cocos2d::Color3B Text(248, 240, 232);
    const cocos2d::Color3B Disabled(100, 100, 100);

    const char* const Font = "Bahnschrift";

    const int TitleSize = 64;
    const int HeadingSize = 42;
    const int ButtonSize = 26;
    const int BodySize = 24;

    inline bool isPastel() {
        return cocos2d::UserDefault::getInstance()
            ->getBoolForKey("pastelTheme", false);
    }

    inline void setPastel(bool enabled) {
        auto preferences = cocos2d::UserDefault::getInstance();

        preferences->setBoolForKey("pastelTheme", enabled);
        preferences->flush();
    }

    inline cocos2d::Color3B backgroundColor() {
        return isPastel()
            ? cocos2d::Color3B(234, 230, 242)
            : DarkUmber;
    }

    inline cocos2d::Color3B titleColor() {
        return isPastel()
            ? cocos2d::Color3B(89, 71, 99)
            : AmberOrange;
    }

    inline cocos2d::Color3B emptyTileColor() {
        return isPastel()
            ? cocos2d::Color3B(201, 192, 213)
            : cocos2d::Color3B(98, 94, 91);
    }

    inline cocos2d::Color3B textColor() {
        return isPastel()
            ? cocos2d::Color3B(53, 40, 63)
            : Text;
    }

    inline void addBackground(cocos2d::Scene* scene) {
        auto background = cocos2d::LayerColor::create(
            cocos2d::Color4B(backgroundColor())
        );

        scene->addChild(background, -1);
    }

    inline cocos2d::Node* createButtonState(
        const std::string& text,
        float width,
        float height,
        const cocos2d::Color3B& backgroundColor,
        const cocos2d::Color3B& borderColor,
        const cocos2d::Color3B& textColor
    ) {
        auto background = cocos2d::LayerColor::create(
            cocos2d::Color4B(backgroundColor),
            width,
            height
        );

        auto border = cocos2d::DrawNode::create();

        border->drawRect(
            cocos2d::Vec2(0, 0),
            cocos2d::Vec2(width, height),
            cocos2d::Color4F(borderColor)
        );

        background->addChild(border);

        auto label = cocos2d::Label::createWithSystemFont(
            text, Font, ButtonSize
        );

        label->setColor(textColor);
        label->setPosition(width / 2.0f, height / 2.0f);
        background->addChild(label);

        return background;
    }

    inline cocos2d::MenuItemSprite* createButton(
        const std::string& text,
        float width,
        float height,
        const cocos2d::ccMenuCallback& callback,
        bool primary = false
    ) {
        if (isPastel()) {
            auto normal = createButtonState(
                text,
                width,
                height,
                primary ? cocos2d::Color3B(158, 131, 196)
                : cocos2d::Color3B(224, 212, 244),
                cocos2d::Color3B(158, 131, 196),
                cocos2d::Color3B(53, 40, 63)
            );

            auto selected = createButtonState(
                text,
                width,
                height,
                cocos2d::Color3B(119, 88, 162),
                cocos2d::Color3B(119, 88, 162),
                cocos2d::Color3B::WHITE
            );

            auto disabled = createButtonState(
                text,
                width,
                height,
                cocos2d::Color3B(217, 211, 225),
                cocos2d::Color3B(190, 181, 201),
                cocos2d::Color3B(145, 137, 155)
            );

            return cocos2d::MenuItemSprite::create(
                normal,
                selected,
                disabled,
                callback
            );
        }

        auto normal = createButtonState(
            text,
            width,
            height,
            primary ? CrimsonRed : DeepTeal,
            primary ? AmberOrange : CyanTeal,
            Text
        );

        auto selected = createButtonState(
            text,
            width,
            height,
            primary ? AmberOrange : CyanTeal,
            primary ? AmberOrange : CyanTeal,
            primary ? DarkUmber : Text
        );

        auto disabled = createButtonState(
            text,
            width,
            height,
            cocos2d::Color3B(53, 43, 44),
            Disabled,
            Disabled
        );

        return cocos2d::MenuItemSprite::create(
            normal,
            selected,
            disabled,
            callback
        );
    }
}
