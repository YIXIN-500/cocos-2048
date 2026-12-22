# 2048 · Rules Specification v1.1

> **Project:** 2048 (`cocos-2048`) · Programming Paradigms, Final Project 2026 · Topic 1
> **Version:** v1.1 ｜ **Date:** 2026-12-18
>
> **This document is the single source of truth for the game logic.**
> If the code and this document disagree, this document wins.
>
> 中文版见 `docs/规则说明.md`（Chinese version in the same folder）。

---

## 0. Terminology

| Term | Code | Meaning |
|---|---|---|
| Board | `Board` | 4×4 integer grid, `0` means empty |
| Tile | `Tile` | One numbered cell on the board |
| Move | `move(dir)` | One player input (arrow key) |
| Valid move | valid move | The board changed (something slid or merged) |
| Spawn | `spawn()` | Place a new tile on a random empty cell |
| Merge | `merge` | Two equal tiles combine into one doubled tile |

**Directions:** `Up` / `Down` / `Left` / `Right`.

**Coordinates:** `cells[row][col]`, where `row = 0` is the **top** row and `col = 0` is the leftmost column.

> ⚠️ Cocos2d-x uses a bottom-left origin with `y` pointing up. When rendering, rows must be flipped (see 8.3).

---

## 1. Board and Movement

### 1.1 Data structure

```cpp
class Board {
public:
    static constexpr int kSize = 4;

    void reset();                                  // clear and spawn two tiles
    bool move(Direction dir, int& scoreGained);    // returns whether the move was valid
    int  at(int row, int col) const;               // 0 means empty
    bool canMove() const;                          // is any direction still possible?
    bool hasReached(int target) const;             // does a tile >= target exist?
    int  maxTile() const;

private:
    int cells_[kSize][kSize] = {};
};
```

### 1.2 The movement algorithm (three passes)

**For every move, apply these three passes independently to each row or column:**

```
(1) Compact: slide all non-zero values toward the movement direction, removing gaps
(2) Merge:   starting from the movement side, merge equal neighbours
             (each tile may merge at most once per move)
(3) Compact: slide again to close the gaps left by merging
```

Example — moving **left**, for one row:

```cpp
// (1) Compact
int tmp[4], n = 0;
for (int c = 0; c < 4; ++c)
    if (cells_[r][c] != 0) tmp[n++] = cells_[r][c];

// (2) Merge (left to right; each tile merges at most once)
int out[4], m = 0;
for (int i = 0; i < n; ++i) {
    if (i + 1 < n && tmp[i] == tmp[i + 1]) {
        int v = tmp[i] * 2;
        out[m++] = v;
        scoreGained += v;      // score = the value of the new tile
        ++i;                   // skip the tile we just consumed
    } else {
        out[m++] = tmp[i];
    }
}

// (3) Pad with zeros
for (int i = m; i < 4; ++i) out[i] = 0;
```

**The `++i` is the whole point.** It enforces "each tile merges at most once per move". Without it, `[2,2,2,2]` would become `[8,0,0,0]`, which is wrong.

### 1.3 Merge examples (memorise these)

**Moving left, `[2,2,2,2]`:**

| Pass | Result |
|---|---|
| Compact | `[2,2,2,2]` |
| Merge | tiles 1+2 → `4`, tiles 3+4 → `4` → `[4,4]` |
| Pad | `[4,4,0,0]` |
| **Score** | **+8** (4 + 4) |

**Other common cases:**

| Row before | After moving left | Score | Note |
|---|---|---|---|
| `[2,2,4]` | `[4,4,0]` | +4 | first two merge, 4 stays |
| `[4,2,2]` | `[4,4,0]` | +4 | last two merge |
| `[2,0,2,2]` | `[4,2,0,0]` | +4 | compacts to `[2,2,2]`, first two merge |
| `[2,2,2]` | `[4,2,0]` | +4 | only the first two merge |
| `[4,4,8,8]` | `[8,16,0,0]` | +24 | two independent merges |

### 1.4 Invalid moves

If the board is **identical before and after** the move, the move is invalid:

- **No tile is spawned**
- **No score is gained**
- Optional: give light feedback (shake / sound)

---

## 2. Spawning

### 2.1 When

- **At game start:** spawn **2** tiles
- **After every valid move:** spawn **1** tile

### 2.2 Value and position

| Item | Rule |
|---|---|
| Value | **2 (90%)** / **4 (10%)** |
| Position | uniformly random among all empty cells |
| No empty cell | spawn nothing (the game should already be over, see 4.2) |

### 2.3 Randomness

- Classic mode: **time-based seed** (different every run)
- Challenge mode: **fixed seed** (same inputs → same result)

---

## 3. Scoring

| Rule | Detail |
|---|---|
| Per merge | score += **the value of the newly created tile** |
| Multiple merges in one move | **accumulate** (`[4,4,8,8]` left = +8 +16 = +24) |
| Invalid move | **no score** |
| Score never decreases | no penalties |
| Display | show current score live; show best score separately |

---

## 4. Game Over Conditions

### 4.1 Reaching 2048

- The first time a tile with value **≥ 2048** appears, a hint "Congratulations 2048!" is shown to the left of the board
- No dialog is shown; the game continues normally
- 2048 is only a high-score target; the game ends only when no move is possible (see 4.2)
- Reaching 2048 does not finish the run and is not submitted to the leaderboard

### 4.2 Game over

The game ends when **all** of the following hold:

```
(1) The board has no empty cells
(2) No two adjacent cells (horizontally or vertically) share the same value
```

Implementation:

```cpp
bool Board::canMove() const {
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c) {
            if (cells_[r][c] == 0) return true;                              // empty cell
            if (c + 1 < 4 && cells_[r][c] == cells_[r][c + 1]) return true;  // right neighbour
            if (r + 1 < 4 && cells_[r][c] == cells_[r + 1][c]) return true;  // lower neighbour
        }
    return false;
}
```

### 4.3 After the game ends

- Show the results screen with final score and largest tile
- Write the score to the leaderboard (see 7)
- Offer "Play again" and "Back to menu"

---

## 5. Fixed-Board Challenge

### 5.1 Differences from classic mode

| Item | Classic | Challenge |
|---|---|---|
| Starting board | 2 random tiles | **preset, fixed** |
| Goal | none (score chasing) | **a target tile value** |
| Move limit | unlimited | **limited** |
| Spawning | time seed | **fixed seed (deterministic)** |
| End condition | no moves left | target reached / moves exhausted / no moves left |

### 5.2 Determinism requirement

**The same sequence of moves must produce exactly the same result.**

```cpp
std::mt19937 rng(challenge.seed);   // seed comes from the level definition
```

- Both spawn position and spawn value come from this single `rng`
- `rand()` and time-based seeds are not allowed in challenge mode

### 5.3 Two preset levels

**Level 1 — "Warm-up"**

| Item | Value |
|---|---|
| Starting board | see below |
| Target | **128** |
| Move limit | **30** |
| Seed | `1001` |

```
2  4  0  0
0  0  0  0
0  0  0  0
0  0  0  0
```

**Level 2 — "Pressure"**

| Item | Value |
|---|---|
| Starting board | see below |
| Target | **512** |
| Move limit | **50** |
| Seed | `2002` |

```
2  2  4  4
2  2  4  4
0  0  0  0
0  0  0  0
```

> These numbers are a **baseline**. Tune them freely, as long as determinism is preserved.

### 5.4 Challenge results

| Situation | Result |
|---|---|
| Target tile reached | **Success** |
| Moves exhausted without reaching target | Failure (show largest tile) |
| No moves left before the limit | Failure |

---

## 6. Save File

### 6.1 What to store

```json
{
  "version": 1,
  "mode": "classic",
  "cells": [[2,4,0,0],[0,0,0,0],[0,0,0,0],[0,0,0,0]],
  "score": 128,
  "reached2048": false,
  "savedAt": "2026-12-05 20:30"
}
```

| Field | Meaning |
|---|---|
| `cells` | full 4×4 board (`0` = empty) |
| `score` | current score |
| `reached2048` | reserved field (always `false`; triggers nothing) |
| `mode` | classic / challenge (challenge also stores level id and moves left) |

### 6.2 When to save

- **After every valid move**, automatically
- Invalid moves are not saved
- Challenge mode **does not save** (runs are short, just restart)

### 6.3 Loading

- Check for a save file at startup
- Save exists → main menu shows "Continue"
- No save → only "New game"

### 6.4 Location

```cpp
std::string path = cocos2d::FileUtils::getInstance()->getWritablePath() + "save_classic.json";
```

> Never hard-code an absolute path.

### 6.5 Corrupted saves

| Situation | Handling |
|---|---|
| File missing | treat as "no save" |
| JSON parse error | treat as "no save", **never crash** |
| `version` mismatch | show "incompatible save", only allow a new game |
| `cells` has wrong dimensions | treat as "no save" |
| Illegal values (negative / not a power of two) | treat as "no save" |

---

## 7. Leaderboard

### 7.1 What to record

| Field | Meaning |
|---|---|
| `score` | final score |
| `maxTile` | largest tile of that run |
| `date` | date (`YYYY-MM-DD`) |

### 7.2 When to record

- **Only when the run ends properly** (when no moves remain)
- **Unfinished / abandoned runs are never recorded**

### 7.3 Rules

| Item | Rule |
|---|---|
| Capacity | **10 entries** |
| Order | score **descending** |
| Overflow | lowest score is dropped |
| Ties | earlier run ranks higher |
| Storage | `UserDefault` or a local JSON file |

### 7.4 Display

- Main menu → "Leaderboard"
- Columns: rank / score / largest tile / date
- Empty board shows "No records yet"

---

## 8. UI and Scenes

### 8.1 Scene flow

```
Main menu
 ├─ Classic     → Game → Results → Main menu
 ├─ Continue    → Game (load save)
 ├─ Challenge   → Level select → Game → Results → Main menu
 ├─ Leaderboard → List → Back
 ├─ Settings    → Volume / fullscreen → Back
 └─ Quit
```

### 8.2 In-game UI elements

| Element | Description |
|---|---|
| 4×4 board | background cells + numbered tiles |
| Score | current score (large) |
| Best score | all-time best (small) |
| Largest tile | max tile on the board |
| Moves left (challenge) | remaining moves / target |
| Buttons | Restart, Back to menu |

### 8.3 Rendering caveat

**Cocos2d-x uses a bottom-left origin with `y` pointing up, while `cells_[0]` is the top row.**

```cpp
// centre of row r, column c
float x = boardOrigin.x + c * kCellSize + kCellSize / 2;
float y = boardOrigin.y + (3 - r) * kCellSize + kCellSize / 2;   // ★ flip the row
```

Without the flip the board renders vertically mirrored — the logic is right but the picture is wrong.

### 8.4 Tile colours (with RGB values)

**Board background**

| Use | Hex | RGB | Color4B |
|---|---|---|---|
| Board background | `#BBADA0` | 187, 173, 160 | `Color4B(187, 173, 160, 255)` |
| Empty cell | `#CDC1B4` | 205, 193, 180 | `Color4B(205, 193, 180, 255)` |

**Tile colours**

| Value | Background Hex | Background RGB | Text colour |
|---|---|---|---|
| 2 | `#EEE4DA` | 238, 228, 218 | `#776E65` dark grey |
| 4 | `#EDE0C8` | 237, 224, 200 | `#776E65` dark grey |
| 8 | `#F2B179` | 242, 177, 121 | white |
| 16 | `#F59563` | 245, 149, 99 | white |
| 32 | `#F67C5F` | 246, 124, 95 | white |
| 64 | `#F65E3B` | 246, 94, 59 | white |
| 128 | `#EDCF72` | 237, 207, 114 | white |
| 256 | `#EDCC61` | 237, 204, 97 | white |
| 512 | `#EDC850` | 237, 200, 80 | white |
| 1024 | `#EDC53F` | 237, 197, 63 | white |
| 2048 | `#EDC22E` | 237, 194, 46 | white |
| >2048 | `#3C3A32` | 60, 58, 50 | white |

**Ready-to-use code**

```
// Tile background colour
cocos2d::Color4B tileColor(int v) {
    switch (v) {
        case 2:    return cocos2d::Color4B(238, 228, 218, 255);
        case 4:    return cocos2d::Color4B(237, 224, 200, 255);
        case 8:    return cocos2d::Color4B(242, 177, 121, 255);
        case 16:   return cocos2d::Color4B(245, 149,  99, 255);
        case 32:   return cocos2d::Color4B(246, 124,  95, 255);
        case 64:   return cocos2d::Color4B(246,  94,  59, 255);
        case 128:  return cocos2d::Color4B(237, 207, 114, 255);
        case 256:  return cocos2d::Color4B(237, 204,  97, 255);
        case 512:  return cocos2d::Color4B(237, 200,  80, 255);
        case 1024: return cocos2d::Color4B(237, 197,  63, 255);
        case 2048: return cocos2d::Color4B(237, 194,  46, 255);
        default:   return cocos2d::Color4B( 60,  58,  50, 255);   // >2048
    }
}

// Text colour: dark grey for 2 and 4, white otherwise
cocos2d::Color4B tileTextColor(int v) {
    return (v <= 4) ? cocos2d::Color4B(119, 110, 101, 255)
                    : cocos2d::Color4B(255, 255, 255, 255);
}

// Board / empty cell background
cocos2d::Color4B kBoardBg = cocos2d::Color4B(187, 173, 160, 255);
cocos2d::Color4B kEmptyBg = cocos2d::Color4B(205, 193, 180, 255);
```

---|---|---|---|
| 2 | `#EEE4DA` | 128 | `#EDCF72` |
| 4 | `#EDE0C8` | 256 | `#EDCC61` |
| 8 | `#F2B179` | 512 | `#EDC850` |
| 16 | `#F59563` | 1024 | `#EDC53F` |
| 32 | `#F67C5F` | 2048 | `#EDC22E` |
| 64 | `#F65E3B` | >2048 | `#3C3A32` |

Text is white for values ≥ 8, dark grey for 2 and 4.

---

## 9. Edge Cases

| # | Situation | Handling |
|---|---|---|
| 1 | Move changes nothing | no spawn, no score, no save |
| 2 | Multiple merges in one move | scores accumulate |
| 3 | A tile trying to merge twice in one move | **forbidden** (the `++i` skip) |
| 4 | Spawning with no empty cell | spawn nothing |
| 5 | Board is full but a merge is still possible | **game continues** |
| 6 | Reaching 2048 | no dialog, no finish; game continues |
| 7 | Playing on after reaching 2048 until no moves remain | only then the score goes to the leaderboard |
| 8 | Challenge: moves exhausted but target already reached | **success** (target wins) |
| 9 | Challenge: same moves | identical result required |
| 10 | Corrupted save file | treat as no save, never crash |
| 11 | Quitting an unfinished run | not recorded |
| 12 | Leaderboard over 10 entries | drop the lowest |

---

## 10. Constants

| Item | Value |
|---|---|
| Board size | 4 × 4 |
| Initial tiles | 2 |
| Tiles per spawn | 1 |
| Spawn probability (2 / 4) | 90% / 10% |
| 2048 target | 2048 (high-score target only; no dialog, no finish) |
| Leaderboard capacity | 10 |
| Level 1: target / moves / seed | 128 / 30 / 1001 |
| Level 2: target / moves / seed | 512 / 50 / 2002 |

---

## 11. Test Cases (20)

```
T1   Move left: [2,2,2,2] -> [4,4,0,0], +8
T2   Move left: [2,2,4,0] -> [4,4,0,0], +4
T3   Move left: [4,2,2,0] -> [4,4,0,0], +4
T4   Move left: [2,0,2,2] -> [4,2,0,0], +4
T5   Move left: [2,2,2,0] -> [4,2,0,0], +4
T6   Move left: [4,4,8,8] -> [8,16,0,0], +24
T7   Move right: [2,2,2,2] -> [0,0,4,4], +8
T8   Move up: a column [2,2,2,2] -> [4,4,0,0]
T9   Invalid move: returns false, no spawn, no score
T10  After a valid move: empty cells decrease by 1
T11  Game over: full board, no merges -> canMove() == false
T12  Not over: full board but a horizontal pair exists -> canMove() == true
T13  Target check: a 2048 tile appears -> hasReached(2048) == true (used by challenge mode)
T14  Spawn probability: out of 1000 spawns, ~90% are 2
T15  Challenge determinism: same level + same moves -> identical board
T16  Save round-trip: reload -> same board and score
T17  Corrupted save: truncated JSON -> treated as no save, no crash
T18  Leaderboard: insert 12 entries -> keep top 10, descending
T19  Leaderboard tie: equal scores -> earlier run first
T20  Challenge: moves exhausted but target reached -> success
```

---

## 12. Mapping to Course Requirements

| Requirement | Section | Status |
|---|---|---|
| 1. Board and controls (4×4, four directions, spawning) | 1, 2 | ✅ |
| 2. Merging and scoring | 1.2, 1.3, 3 | ✅ |
| 3. Game over + restart / back to menu | 4, 8 | ✅ |
| 4. Fixed-board challenge (2 levels) | 5 | ✅ |
| 5. Save file + leaderboard | 6, 7 | ✅ |
| Documentation: responsibilities, interactions, rule states | whole document | ✅ |
| At least 3 C++ features | see below | ✅ |

**C++ features used:**

| Feature | Where |
|---|---|
| Classes and encapsulation | `Board` keeps its 4×4 data private, exposes only `move`/`at`/`canMove` |
| STL containers | `std::vector<Tile*>` for tiles, `std::map` for the leaderboard |
| Inheritance and polymorphism | `GameScene` / `ChallengeScene` derive from `cocos2d::Scene`; `Tile : public Sprite` |
| Templates | `std::array<int, 4>` or generic containers |
| Exception handling | JSON parse failures throw; the caller falls back to "no save" |
| Operator overloading | `operator<<` for `Direction`, used in logging |

---

## 13. Change Log

| Version | Date | Change |
|---|---|---|
| v1.0 | 2026-12-05 | Initial version: board / movement / merging / scoring / spawning / game over / challenge / save / leaderboard / UI / tests |
| v1.1 | 2026-12-18 | Removed the "Reaching 2048" dialog: play continues, no prompt, no finish |
