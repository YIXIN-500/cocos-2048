#include "SaveSystem.h"
#include "cocos2d.h"

#include "json/document.h"              //解析json
#include "json/stringbuffer.h"          //文本缓冲区
#include "json/writer.h"                //写json

#include <algorithm>                    //
#include <ctime>                        //记录时间
#include <fstream>                      //文件读写
#include <stdexcept>                    //异常
#include <cstdio>

USING_NS_CC;

namespace core {
    namespace {
        const char* kSaveFile = "save_classic.json";
        const char* kScoreFile = "leaderboard.json";
        const int kMaxScores = 10;
        const int kSaveVersion = 1;

        std::string filePath(const char* name) {
            return FileUtils::getInstance()->getWritablePath() + name;
        }

        std::string today() {
            std::time_t t = std::time(nullptr);
            std::tm tm{};
            localtime_s(&tm, &t);
            char buf[16] = { 0 };
            std::strftime(buf, sizeof(buf), "%Y-%m-%d", &tm);
            return buf;
        }

        void writeFile(const std::string& path, const std::string& content) {
            std::ofstream ofs(path, std::ios::binary);
            if (!ofs) {
                throw std::runtime_error("cannot open file:" + path);
            }
            ofs << content;
            if (!ofs.good()) {
                throw std::runtime_error("write failed:" + path);
            }
        }
    }

    //==========================================================================================
    //存档
    
    bool SaveSystem::saveGame(const int cells[4][4], int score, bool reached2048) {
        rapidjson::StringBuffer buffer;
        rapidjson::Writer<rapidjson::StringBuffer>w(buffer);

        w.StartObject();                                            //开始一个对象
        w.Key("version");   w.Int(kSaveVersion);                    //写一个建，然后写一个值
        w.Key("score");     w.Int(score);                           
        w.Key("reached2048"); w.Bool(reached2048);                  
        w.Key("date");      w.String(today().c_str());              
        w.Key("cells");
        w.StartArray();                                             //开始一个数组
        for (int r = 0; r < 4; ++r)
        {
            w.StartArray();                                         //开始一个数组
            for (int c = 0; c < 4; ++c) {
                w.Int(cells[r][c]);
            }
            w.EndArray();                                           //结束数组
        }
        w.EndArray();                                               //结束数组
        w.EndObject();                                              //结束对象

        try {
            writeFile(filePath(kSaveFile), buffer.GetString());
            CCLOG("saved to: %s", filePath(kSaveFile).c_str());
            return true;
        }
        catch(const std::exception& e){
            CCLOG("SaveSystem::saveGame failed: %s", e.what());
            return false;
        }
    }

    bool SaveSystem::loadGame(int cells[4][4], int& score, bool& reached2048) {
        const std::string path = filePath(kSaveFile);
        if (!FileUtils::getInstance()->isFileExist(path)) {
            return false;
        }

        const std::string content = FileUtils::getInstance()->getStringFromFile(path);
        if (content.empty()) {
            return false;
        }

        rapidjson::Document doc;
        doc.Parse(content.c_str());
        if (doc.HasParseError() || !doc.IsObject()) {
            CCLOG("SaveSystem: corrupted save file");
            return false;
        }

        if (!doc.HasMember("version") || !doc["version"].IsInt()) return false;
        if (doc["version"].GetInt() != kSaveVersion) return false;

        if (!doc.HasMember("score") || !doc["score"].IsInt()) return false;
        if (!doc.HasMember("reached2048") || !doc["reached2048"].IsBool()) return false;
        if (!doc.HasMember("cells") || !doc["cells"].IsArray()) return false;

        const rapidjson::Value& arr = doc["cells"];
        if (arr.Size() != 4) return false;

        int tmp[4][4] = {};
        for (rapidjson::SizeType r = 0; r < 4; ++r) {
            if (!arr[r].IsArray() || arr[r].Size() != 4) return false;
            for (rapidjson::SizeType c = 0; c < 4; ++c) {
                if (!arr[r][c].IsInt()) return false;
                tmp[r][c] = arr[r][c].GetInt();
            }
        }

        // 全部检查通过，才写回调用方的数组
        for (int r = 0; r < 4; ++r)
            for (int c = 0; c < 4; ++c)
                cells[r][c] = tmp[r][c];

        score = doc["score"].GetInt();
        reached2048 = doc["reached2048"].GetBool();
        return true;
    }
// ============================================================
// 存档辅助
// ============================================================

bool SaveSystem::hasSave() {
    return FileUtils::getInstance()->isFileExist(filePath(kSaveFile));
}

void SaveSystem::deleteSave() {
    const std::string path = filePath(kSaveFile);
    if (FileUtils::getInstance()->isFileExist(path)) {
        std::remove(path.c_str());
    }
}

// ============================================================
// 排行榜
// ============================================================

std::vector<ScoreEntry> SaveSystem::loadScores() {
    std::vector<ScoreEntry> result;

    const std::string path = filePath(kScoreFile);
    if (!FileUtils::getInstance()->isFileExist(path)) {
        return result;
    }

    const std::string content = FileUtils::getInstance()->getStringFromFile(path);
    if (content.empty()) {
        return result;
    }

    rapidjson::Document doc;
    doc.Parse(content.c_str());
    if (doc.HasParseError() || !doc.IsArray()) {
        CCLOG("SaveSystem: corrupted leaderboard file");
        return result;
    }

    for (rapidjson::SizeType i = 0; i < doc.Size(); ++i) {
        const rapidjson::Value& item = doc[i];
        if (!item.IsObject()) continue;
        if (!item.HasMember("score") || !item["score"].IsInt()) continue;
        if (!item.HasMember("maxTile") || !item["maxTile"].IsInt()) continue;

        ScoreEntry e;
        e.score = item["score"].GetInt();
        e.maxTile = item["maxTile"].GetInt();
        if (item.HasMember("date") && item["date"].IsString()) {
            e.date = item["date"].GetString();
        }
        result.push_back(e);
    }

    std::sort(result.begin(), result.end(),
        [](const ScoreEntry& a, const ScoreEntry& b) {
            return a.score > b.score;
        });

    if (result.size() > static_cast<size_t>(kMaxScores)) {
        result.resize(kMaxScores);
    }
    return result;
}

void SaveSystem::addScore(int score, int maxTile) {
    std::vector<ScoreEntry> list = loadScores();

    ScoreEntry e;
    e.score = score;
    e.maxTile = maxTile;
    e.date = today();
    list.push_back(e);

    std::sort(list.begin(), list.end(),
        [](const ScoreEntry& a, const ScoreEntry& b) {
            return a.score > b.score;
        });

    if (list.size() > static_cast<size_t>(kMaxScores)) {
        list.resize(kMaxScores);
    }

    rapidjson::StringBuffer buffer;
    rapidjson::Writer<rapidjson::StringBuffer> w(buffer);
    w.StartArray();
    for (const auto& item : list) {
        w.StartObject();
        w.Key("score");   w.Int(item.score);
        w.Key("maxTile"); w.Int(item.maxTile);
        w.Key("date");    w.String(item.date.c_str());
        w.EndObject();
    }
    w.EndArray();

    try {
        writeFile(filePath(kScoreFile), buffer.GetString());
    }
    catch (const std::exception& e) {
        CCLOG("SaveSystem::addScore failed: %s", e.what());
    }
}

}
