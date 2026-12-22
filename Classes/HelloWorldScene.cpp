/****************************************************************************
 Copyright (c) 2017-2018 Xiamen Yaji Software Co., Ltd.
 
 http://www.cocos2d-x.org
 
 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:
 
 The above copyright notice and this permission notice shall be included in
 all copies or substantial portions of the Software.
 
 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 THE SOFTWARE.
 ****************************************************************************/

#include "HelloWorldScene.h"
#include "SimpleAudioEngine.h"
#include "MainMenuScene.h"
#include "SaveSystem.h"
#include "Theme.h"

USING_NS_CC;

namespace {
    // 方块背景色（规则书 8.4）
    cocos2d::Color4B tileColor(int v) {
        if (Theme::isPastel()) {
            switch (v) {
            case 2:    return cocos2d::Color4B(247, 219, 231, 255);
            case 4:    return cocos2d::Color4B(224, 212, 244, 255);
            case 8:    return cocos2d::Color4B(204, 232, 225, 255);
            case 16:   return cocos2d::Color4B(248, 220, 183, 255);
            case 32:   return cocos2d::Color4B(168, 200, 232, 255);
            case 64:   return cocos2d::Color4B(204, 172, 217, 255);
            case 128:  return cocos2d::Color4B(230, 161, 183, 255);
            case 256:  return cocos2d::Color4B(158, 131, 196, 255);
            case 512:  return cocos2d::Color4B(130, 181, 165, 255);
            case 1024: return cocos2d::Color4B(237, 179, 143, 255);
            case 2048: return cocos2d::Color4B(119, 88, 162, 255);
            default:   return cocos2d::Color4B(89, 71, 99, 255);
            }
        }

        switch (v) {
        case 2:    return cocos2d::Color4B(152, 47, 35, 255);
        case 4:    return cocos2d::Color4B(Theme::DeepTeal);
        case 8:    return cocos2d::Color4B(185, 96, 37, 255);
        case 16:   return cocos2d::Color4B(138, 98, 69, 255);
        case 32:   return cocos2d::Color4B(Theme::CyanTeal);
        case 64:   return cocos2d::Color4B(Theme::CrimsonRed);
        case 128:  return cocos2d::Color4B(195, 52, 3, 255);
        case 256:  return cocos2d::Color4B(Theme::AmberOrange);
        case 512:  return cocos2d::Color4B(255, 171, 70, 255);
        case 1024: return cocos2d::Color4B(255, 207, 131, 255);
        case 2048: return cocos2d::Color4B(255, 228, 181, 255);
        default:   return cocos2d::Color4B(255, 240, 210, 255);
        }
    }

    // 文字色：2 和 4 用深灰，其余白色
    cocos2d::Color3B tileTextColor(int v) {
        if (Theme::isPastel()) {
            return v >= 2048
                ? cocos2d::Color3B::WHITE
                : cocos2d::Color3B(53, 40, 63);
        }

        return v >= 256
            ? Theme::DarkUmber
            : Theme::Text;
    }

    // 字号：位数越多越小，防止超出格子
    int tileFontSize(int v) {
        if (v < 100)   return 44;
        if (v < 1000)  return 38;
        if (v < 10000) return 30;
        return 24;
    }
}

Scene* HelloWorld::createScene()
{
    return HelloWorld::create();
}

// Print useful error message instead of segfaulting when files are not there.
static void problemLoading(const char* filename)
{
    printf("Error while loading: %s\n", filename);
    printf("Depending on how you compiled you might have to add 'Resources/' in front of filenames in HelloWorldScene.cpp\n");
}

// on "init" you need to initialize your instance
bool HelloWorld::init()
{
    //////////////////////////////
    // 1. super init first
    if ( !Scene::init() )
    {
        return false;
    }

    Theme::addBackground(this);

    //随机棋盘生成
    int cells[4][4] = {};
    int score = 0;
    bool reached = false;

    if (core::SaveSystem::loadGame(cells, score, reached)) {
        // 有存档：恢复
        board_.loadCells(cells);
        board_.loadScore(score);
        reached2048Shown_ = reached;
    }
    else {
        // 没存档：新开一局
        board_.reset();
    }

    boardNode_ = Node::create();
    this->addChild(boardNode_);

    //分数字段显示
    scoreLabel_ = Label::createWithSystemFont("SCORE: 0", "Arial", 30);
    scoreLabel_->setAnchorPoint(Vec2(0, 0.5));
    scoreLabel_->setPosition(Vec2(40, 615));
    scoreLabel_->setColor(Theme::textColor());
    this->addChild(scoreLabel_);

    //游戏结束显示
    gameOverLabel_ = Label::createWithSystemFont("GameOver\n R:restart", "Arial", 50);
    gameOverLabel_->setPosition(Vec2(480, 320));
    gameOverLabel_->setColor(Color3B(200, 60, 60));
    gameOverLabel_->setVisible(false);              //控制是否显示
    this->addChild(gameOverLabel_);

    // 挑战模式信息栏（目标 / 剩余步数）
    infoLabel_ = Label::createWithSystemFont("", "Arial", 24);
    infoLabel_->setAnchorPoint(Vec2(1, 0.5));
    infoLabel_->setPosition(Vec2(920, 615));
    infoLabel_->setColor(Theme::textColor());
    this->addChild(infoLabel_);

    // 撤销提示
    undoLabel_ = Label::createWithSystemFont("UNDO: 0", "Arial", 24);
    undoLabel_->setAnchorPoint(Vec2(0, 0.5));
    undoLabel_->setPosition(Vec2(40, 580));
    undoLabel_->setColor(Theme::textColor());
    this->addChild(undoLabel_);

    // 达成 2048 的提示（棋盘左侧空白处）
    reachedLabel_ = Label::createWithSystemFont(
        "Congratulations\n2048!", "Microsoft YaHei", 34);
    reachedLabel_->setPosition(Vec2(122, 330));
    reachedLabel_->setColor(Theme::titleColor());
    reachedLabel_->setVisible(reached2048Shown_);
    this->addChild(reachedLabel_);
    rebuildBoard();

    // 注册键盘监听
    auto listener = EventListenerKeyboard::create();            //创建一个键盘监听器对象

    //负责键盘按下后干什么
    listener->onKeyPressed = [this](EventKeyboard::KeyCode code, Event* event) {
        //按下R重开
        if (code == EventKeyboard::KeyCode::KEY_R)
        {
            if (mode_ != 0) {
                startChallenge(mode_);
            }
            else {
                board_.reset();
                reached2048Shown_ = false;
                if (reachedLabel_) {
                    reachedLabel_->setVisible(false);
                }
                rebuildBoard();
            }

            gameOverLabel_->setVisible(false);
            return;
        }

        //模式选择
        if (code == EventKeyboard::KeyCode::KEY_1) {
            startChallenge(1);
            return;
        }
        if (code == EventKeyboard::KeyCode::KEY_2) {
            startChallenge(2);
            return;
        }
        if (code == EventKeyboard::KeyCode::KEY_0) {
            mode_ = 0;
            gameover_ = false;
            board_.reset();
            reached2048Shown_ = false;
            if (reachedLabel_) {
                reachedLabel_->setVisible(false);
            }
            gameOverLabel_->setVisible(false);
            rebuildBoard();
            return;
        }
        if (code == EventKeyboard::KeyCode::KEY_ESCAPE) {
            cocos2d::Director::getInstance()->replaceScene(
                MainMenuScene::createScene()
            );
        }
        if (code == EventKeyboard::KeyCode::KEY_SPACE) {
            int s = 0;
            if (board_.undo(s)) {
                if (mode_ != 0) {
                    ++movesLeft_;
                }

                if (mode_ == 0) {
                    if (!board_.hasReached(2048)) {
                        reached2048Shown_ = false;
                        if (reachedLabel_) {
                            reachedLabel_->setVisible(false);
                        }
                    }

                    int cells[4][4];
                    for (int r = 0; r < 4; ++r)
                        for (int c = 0; c < 4; ++c)
                            cells[r][c] = board_.at(r, c);
                    core::SaveSystem::saveGame(cells, board_.score(), reached2048Shown_);
                }
                
                rebuildBoard();
            }
            return;
        }


        //游戏结束，方向键不生效
        if (gameover_)return;


        //按建方向判定
        core::Direction dir;
        bool ok = true;

        switch (code) {
        case EventKeyboard::KeyCode::KEY_LEFT_ARROW:  dir = core::Direction::Left;  break;
        case EventKeyboard::KeyCode::KEY_RIGHT_ARROW: dir = core::Direction::Right; break;
        case EventKeyboard::KeyCode::KEY_UP_ARROW:    dir = core::Direction::Up;    break;
        case EventKeyboard::KeyCode::KEY_DOWN_ARROW:  dir = core::Direction::Down;  break;
        default: ok = false; break;
        }
        if (!ok) return;

        //判定是否还能移动
        int gained = 0;
        if (board_.move(dir, gained)) {
            if (mode_ != 0) {
                --movesLeft_;
            }

            if (mode_ == 0) {
                // 首次达成 2048：在棋盘左侧显示提示（不弹窗，游戏继续）
                if (!reached2048Shown_ && board_.hasReached(2048)) {
                    reached2048Shown_ = true;
                    if (reachedLabel_) {
                        reachedLabel_->setVisible(true);
                    }
                }

                int cells[4][4];
                for (int r = 0; r < 4; ++r)
                    for (int c = 0; c < 4; ++c)
                        cells[r][c] = board_.at(r, c);
                core::SaveSystem::saveGame(cells, board_.score(), reached2048Shown_);
            }
            rebuildBoard();
            checkGameState();
        }
        };

    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);   //把监听器交给场景的事件系统 

    
    return true;
}

void HelloWorld::rebuildBoard() {
    boardNode_->removeAllChildren();

    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            float x = 245 + c * 120;
            float y = 90 + (3 - r) * 120;

            // 底色格（所有格子都画）
            auto bg = LayerColor::create(Color4B(Theme::emptyTileColor()), 110, 110);           
            bg->setPosition(Vec2(x, y));
            boardNode_->addChild(bg);

            int v = board_.at(r, c);
            if (v == 0) continue;      // 空格子不画数字

            // 有数字：按数值取色
            auto tile = LayerColor::create(tileColor(v), 110, 110);
            tile->setPosition(Vec2(x, y));
            boardNode_->addChild(tile);

            // 数字：字号随位数变，颜色按底色选
            auto num = Label::createWithSystemFont(std::to_string(v), "Arial", tileFontSize(v));
            num->setPosition(Vec2(55, 55));
            num->setColor(tileTextColor(v));
            tile->addChild(num);
        }
    }

    if (scoreLabel_)
    {
        scoreLabel_->setString("SCORE: " + std::to_string(board_.score()));
    }

    if (infoLabel_) {
        if (mode_ != 0) {
            infoLabel_->setString("Game Object:" + std::to_string(target_) +
                " Remaining steps:" + std::to_string(movesLeft_));
            infoLabel_->setVisible(true);
        }
        else {
            infoLabel_->setVisible(false);//经典模式不显示
        }
    }

    if (undoLabel_) {
        undoLabel_->setString("UNDO: " + std::to_string(board_.undoSteps()));
    }
}

cocos2d::Scene* HelloWorld::createChallengeScene(int levelId) {
    auto scence = HelloWorld::create();
    if (scence) {
        scence->startChallenge(levelId);
    }
    return scence;
}

void HelloWorld::startChallenge(int level)
{
    mode_ = level;
    gameover_ = false;
    reached2048Shown_ = false;
    if (reachedLabel_) {
        reachedLabel_->setVisible(false);
    }

    if (level == 1) {
        int cells[4][4] = {
           { 2, 4, 0, 0 },
           { 0, 0, 0, 0 },
           { 0, 0, 0, 0 },
           { 0, 0, 0, 0 }
        };
        board_.loadCells(cells);
        board_.loadScore(0);
        board_.setSeed(1001);
        target_ = 128;
        movesLeft_ = 30;
    }
    else
    {
        int cells[4][4] = {
            { 2, 2, 4, 4 },
            { 2, 2, 4, 4 },
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 }
        };
        board_.loadCells(cells);
        board_.loadScore(0);
        board_.setSeed(2002);
        target_ = 512;
        movesLeft_ = 50;
    }
    gameOverLabel_->setVisible(false);   // 万一正显示着"游戏结束"，收起来
    rebuildBoard();
}

void HelloWorld::checkGameState() {
    //挑战模式：判定输赢
    if (mode_ != 0) {
        if (board_.hasReached(target_)) {
            gameover_ = true;
            cocos2d::Director::getInstance()->replaceScene(
                ResultScene::createScene(board_.score(), board_.maxTile(), "Challenge Complete")
            );
            
            return;
        }
        if (movesLeft_ <= 0 || !board_.canMove()) {
            gameover_ = true;
            cocos2d::Director::getInstance()->replaceScene(
                ResultScene::createScene(board_.score(), board_.maxTile(),"Challenge Failed")
            );
        }
        return;
    }

    //经典模式
    if (!board_.canMove()) {
        gameover_ = true;
        core::SaveSystem::addScore(board_.score(), board_.maxTile());//  写排行榜
        core::SaveSystem::deleteSave();                             // 删存档（对局已结束）
        cocos2d::Director::getInstance()->replaceScene(
            ResultScene::createScene(board_.score(), board_.maxTile())
        );
    }
}

void HelloWorld::menuCloseCallback(Ref* pSender)
{
    //Close the cocos2d-x game scene and quit the application
    Director::getInstance()->end();

    /*To navigate back to native iOS screen(if present) without quitting the application  ,do not use Director::getInstance()->end() as given above,instead trigger a custom event created in RootViewController.mm as below*/

    //EventCustom customEndEvent("game_scene_close_event");
    //_eventDispatcher->dispatchEvent(&customEndEvent);


}
