#include "game/RunState.h"

#include <algorithm>

namespace sr {

void RunState::newRun(int startLevel) {
    m_lives = kStartLives;
    m_score = 0;
    m_level = std::max(startLevel, 1);
}

bool RunState::loseLife() {
    if (m_lives > 0) {
        --m_lives;
    }
    return m_lives == 0;
}

bool RunState::gainLife() {
    if (m_lives >= kMaxLives) {
        return false;
    }
    ++m_lives;
    return true;
}

void RunState::levelCleared() {
    ++m_score;
    ++m_level;
    m_best = std::max(m_best, m_score);
}

uint32_t nextLevelSeed(uint32_t current, bool fixedSeeds, uint32_t entropy) {
    if (fixedSeeds) {
        return current + 1;
    }
    uint32_t seed = 1 + entropy % kMaxRandomSeed;
    if (seed == current) { // This part of the code - never the same level twice in a row
        seed = seed % kMaxRandomSeed + 1;
    }
    return seed;
}

} // This part of the code is for the namespace sr
