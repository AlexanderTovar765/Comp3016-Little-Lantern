#pragma once
#include <cstdint>

namespace sr {

// This part of the code - Picks the seed for the next level (added after playtesting: every game used to start on
// seed 1 and count up, so the levels always came in the same order).
//  - In normal play (`fixedSeeds` false) the next seed is random: it comes from `entropy`
//    (any random number, e.g. from std::random_device), kept between 1 and kMaxRandomSeed
//    so it stays short enough to read on the HUD, and never the same as `current`.
//  - With --seed on the command line (`fixedSeeds` true) it is just current + 1, so tests,
//    screenshots and anything written about a particular seed can be repeated exactly.
constexpr uint32_t kMaxRandomSeed = 99999;
uint32_t nextLevelSeed(uint32_t current, bool fixedSeeds, uint32_t entropy);

// This part of the code - One attempt at the game, added after playtest round 1: the player has a few lives,
// loses one for each fall, and scores one point for every level cleared. Losing the
// last life ends the run (game over). Contains no rendering or input code, so it is
// unit-tested directly.
class RunState {
public:
    static constexpr int kStartLives = 3;
    static constexpr int kMaxLives = 9; // This part of the code - extra-life hearts can't take you past this (HUD shows "& X9" above 5)

    // This part of the code - Starts a fresh run: full lives, score 0, level 1. The best score is kept.
    void newRun(int startLevel = 1);

    // This part of the code - Takes away a life. Returns true if that was the last one (game over).
    bool loseLife();
    // This part of the code - Adds a life (an extra-life heart). Returns false if already at the maximum.
    bool gainLife();
    // This part of the code - The current level has been completed: score goes up and the next level begins.
    void levelCleared();

    int lives() const { return m_lives; }
    int score() const { return m_score; }            // This part of the code - levels cleared in this run
    int best() const { return m_best; }              // This part of the code - best score since the game started
    int levelNumber() const { return m_level; }      // This part of the code - the level being played (1, 2, 3...)
    bool isOver() const { return m_lives <= 0; }

private:
    int m_lives = kStartLives;
    int m_score = 0;
    int m_best = 0;
    int m_level = 1;
};

} // This part of the code is for the namespace sr
