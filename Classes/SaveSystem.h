#pragma once
#include <string>
#include <vector>

namespace core {


    //排行榜的数据变量
    struct ScoreEntry {
        int score = 0;
        int maxTile = 0;
        std::string date;
    };

    class SaveSystem {
    public:
        //存档相关
        static bool saveGame(const int cells[4][4], int score, bool reached2048);
        static bool loadGame(int cells[4][4], int& score, bool& reached2048);
        static bool hasSave();
        static void deleteSave();

        //排行榜
        static void addScore(int score, int maxTile);
        static std::vector<ScoreEntry> loadScores();
    
    };
}
