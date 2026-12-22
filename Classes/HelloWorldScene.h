#ifndef __HELLOWORLD_SCENE_H__
#define __HELLOWORLD_SCENE_H__

#include "cocos2d.h"
#include "Board.h"
#include "ResultScene.h"

class HelloWorld : public cocos2d::Scene
{
public:
    static cocos2d::Scene* createScene();
    static cocos2d::Scene* createChallengeScene(int levelId);   // 指定关卡

    virtual bool init();
    
    // a selector callback
    void menuCloseCallback(cocos2d::Ref* pSender);
    
    // implement the "static create()" method manually
    CREATE_FUNC(HelloWorld);

private:
    core::Board board_;
    cocos2d::Node* boardNode_ = nullptr;                
    cocos2d::Label* scoreLabel_ = nullptr;              
    cocos2d::Label* gameOverLabel_ = nullptr;    

    //挑战模式
    int mode_ = 0;                          //0=经典，1=挑战1，2=挑战2
    int movesLeft_ = 0;                     //剩余步数
    int target_ = 0;                        //目标数字
    cocos2d::Label* infoLabel_ = nullptr;   //“目标128 / 剩余步数 30 步”
    cocos2d::Label* undoLabel_ = nullptr;   //显示可撤销步数
    cocos2d::Label* reachedLabel_ = nullptr;   // 达成 2048 的提示（棋盘左侧）
    bool reached2048Shown_ = false;            // 本局是否已提示过

    void rebuildBoard();                    //创建格子
    void startChallenge(int level);         //开始挑战模式
    void checkGameState();

    bool gameover_ = false;
};

#endif // __HELLOWORLD_SCENE_H__
