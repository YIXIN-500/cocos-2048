#include "Board.h"
#include <vector>
#include <utility>

namespace core {

// ============================================================
// 构造 / 种子
// ============================================================

Board::Board() : rng_(std::random_device{}()) {
    // 默认用真随机种子，每局不同
}

void Board::setSeed(uint32_t seed) {
    // 挑战模式用固定种子，保证"相同操作 → 相同结果"
    rng_.seed(seed);
}

// ============================================================
// 重置
// ============================================================

void Board::reset() {
    for (int r = 0; r < kSize; ++r)
        for (int c = 0; c < kSize; ++c)
            cells_[r][c] = 0;

    score_ = 0;

    spawnTile();   // 规则书 2.1：开局生成两个
    spawnTile();
    history_.clear();
}

// ============================================================
// 核心：把一行向左滑动合并
//   入参 line：这一行的 4 个数字（已按"从移动方向看过去"的顺序排好）
//   入参 gained：累加本次得分
//   返回：这一行有没有变化
// ============================================================

bool Board::slideLine(int line[kSize], int& gained) {
    // 压缩：把非 0 的数挑出来，去掉中间的空格
    int tmp[kSize] = { 0, 0, 0, 0 };
    int n = 0;
    for (int i = 0; i < kSize; ++i)
    {
        if (line[i] != 0)
        {
            tmp[n] = line[i];
            ++n;
        }
    }

    // 合并：从左往右，相邻相同就合成双倍
    int out[kSize] = { 0, 0, 0, 0 };
    int m = 0;
    for (int i = 0; i < n; ++i)
    {
        if (i + 1 < n && tmp[i] == tmp[i + 1])
        {
            int v = tmp[i] * 2;
            out[m] = tmp[i] + tmp[i + 1];
            m = m + 1;
            gained += v;
            i++;                    // 跳过被合并的那个
        }
        else
        {
            out[m] = tmp[i];
            m = m + 1;
        }
    }

    // 写回：把 out 写回 line，并判断有没有变化
    bool changed = false;
    for (int i = 0; i < kSize; ++i)
    {
        if (line[i] != out[i])
            changed = true;
        line[i] = out[i];
    }

    return changed;
}

// ============================================================
// 移动：对 4 条线分别做"提取 → 滑动 → 写回"
// ============================================================

bool Board::move(Direction dir, int& scoreGained) {
    //记录快照
    Snapshot snap;
    for (int r = 0; r < kSize; ++r)
    {
        for (int c = 0; c < kSize; ++c) {
            snap.cells[r][c] = cells_[r][c];
        }
        snap.score = score_;
    }
    int gained = 0;
    bool any = false;

    for (int i = 0; i < kSize; ++i) {
        int line[kSize] = {0, 0, 0, 0};

        // ---------- 提取 ----------
        // 口诀：把"移动方向的那一端"放到 line[0]
        for (int j = 0; j < kSize; ++j) {
            switch (dir) {
                case Direction::Left:
                    line[j] = cells_[i][j];                 // 第 i 行，从左到右
                    break;
                case Direction::Right:
                    line[j] = cells_[i][kSize - 1 - j];     // 第 i 行，从右到左
                    break;
                case Direction::Up:
                    line[j] = cells_[j][i];                 // 第 i 列，从上到下
                    break;
                case Direction::Down:
                    line[j] = cells_[kSize - 1 - j][i];     // 第 i 列，从下到上
                    break;
            }
        }

        if (slideLine(line, gained)) any = true;

        // ---------- 写回（顺序必须和提取一模一样）----------
        for (int j = 0; j < kSize; ++j) {
            switch (dir) {
                case Direction::Left:
                    cells_[i][j] = line[j];
                    break;
                case Direction::Right:
                    cells_[i][kSize - 1 - j] = line[j];
                    break;
                case Direction::Up:
                    cells_[j][i] = line[j];
                    break;
                case Direction::Down:
                    cells_[kSize - 1 - j][i] = line[j];
                    break;
            }
        }
    }

    if (any) {
        // 有效移动才记入撤销栈
        history_.push_back(snap);
        if (history_.size() > static_cast<size_t>(kMaxHistory)) {
            history_.erase(history_.begin());
        }

        // 有效移动：加分 + 生成一个新方块
        score_ += gained;
        scoreGained = gained;
        spawnTile();
    } else {
        // 无效移动：不加分、不生成
        scoreGained = 0;
    }

    return any;
}

bool Board::undo(int& outScore) {
    if (history_.empty()) {
        return false;
    }
    const Snapshot& s = history_.back();
    for (int r = 0; r < kSize; ++r) {
        for (int c = 0; c < kSize; ++c)
            cells_[r][c] = s.cells[r][c];
    }
    score_ = s.score;

    history_.pop_back();
    outScore = score_;
    return true;
}

// ============================================================
// 判负：还有空格，或还有相邻相同的格子 → 还能动
// ============================================================

bool Board::canMove() const {
    for (int r = 0; r < kSize; ++r) {
        for (int c = 0; c < kSize; ++c) {
            if (cells_[r][c] == 0) return true;                                 // 有空格
            if (c + 1 < kSize && cells_[r][c] == cells_[r][c + 1]) return true; // 右邻相同
            if (r + 1 < kSize && cells_[r][c] == cells_[r + 1][c]) return true; // 下邻相同
        }
    }
    return false;
}

// ============================================================
// 查询
// ============================================================

bool Board::hasReached(int target) const {
    for (int r = 0; r < kSize; ++r)
        for (int c = 0; c < kSize; ++c)
            if (cells_[r][c] >= target) return true;
    return false;
}

int Board::maxTile() const {
    int mx = 0;
    for (int r = 0; r < kSize; ++r)
        for (int c = 0; c < kSize; ++c)
            if (cells_[r][c] > mx) mx = cells_[r][c];
    return mx;
}

// ============================================================
// 存档用
// ============================================================

void Board::loadCells(const int src[kSize][kSize]) {
    for (int r = 0; r < kSize; ++r)
        for (int c = 0; c < kSize; ++c)
            cells_[r][c] = src[r][c];
    history_.clear();
}

// ============================================================
// 生成新方块：随机空格，90% 出 2，10% 出 4
// ============================================================

void Board::spawnTile() {
    // 1. 收集所有空格
    std::vector<std::pair<int, int>> empty;
    for (int r = 0; r < kSize; ++r)
        for (int c = 0; c < kSize; ++c)
            if (cells_[r][c] == 0)
                empty.emplace_back(r, c);

    if (empty.empty()) return;   // 没空格就不生成（此时应该已经判负）

    // 2. 随机选一个空格
    std::uniform_int_distribution<int> pick(0, static_cast<int>(empty.size()) - 1);
    auto pos = empty[pick(rng_)];

    // 3. 90% 出 2，10% 出 4
    std::uniform_int_distribution<int> val(1, 10);
    cells_[pos.first][pos.second] = (val(rng_) == 1) ? 4 : 2;
}

} // namespace core
