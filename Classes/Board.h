#pragma once
#include <cstdint>
#include <random>
#include <vector>

namespace core {

// 移动方向
enum class Direction { Up, Down, Left, Right };

// 2048 棋盘：4x4 整数网格，0 表示空
// 本类不依赖 cocos2d，可单独编译、单独测试
class Board {
public:
    static constexpr int kMaxHistory = 3;
    static constexpr int kSize = 4;

    Board();

    // 设置随机种子（挑战模式用固定种子，保证可复现）
    void setSeed(uint32_t seed);

    // 清空棋盘并生成两个方块
    void reset();

    // 移动：返回是否有效移动；scoreGained 输出本次得分
    // 有效移动后会自动生成一个新方块
    bool move(Direction dir, int& scoreGained);

    // 读取格子（0 = 空）
    int at(int row, int col) const { return cells_[row][col]; }

    // 四个方向是否还有解
    bool canMove() const;

    // 是否已出现 >= target 的方块
    bool hasReached(int target) const;

    // 当前盘面最大方块
    int maxTile() const;

    int score() const { return score_; }

    // 存档用
    void loadCells(const int src[kSize][kSize]);
    void loadScore(int s) { score_ = s; }

    bool undo(int& outScore);
    int undoSteps()const {
        return static_cast<int>(history_.size());
    }

private:
    void spawnTile();
    bool slideLine(int line[kSize], int& gained);   // 把一行向左滑动合并

    struct Snapshot {
        int cells[kSize][kSize];
        int score;
    };
    std::vector<Snapshot> history_;

    int cells_[kSize][kSize] = {};
    int score_ = 0;
    std::mt19937 rng_;
};

} // namespace core
