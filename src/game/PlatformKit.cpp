#include "game/PlatformKit.h"

#include <algorithm>
#include <cmath>

namespace sr {

namespace {

// This part of the code - A small, repeatable random number in 0..1 for value `i` of a platform.
float rand01(uint32_t salt, uint32_t i) {
    uint32_t h = salt * 0x9E3779B1u + i * 0x85EBCA77u;
    h ^= h >> 15;
    h *= 0x2C1B3C6Du;
    h ^= h >> 12;
    h *= 0x297A2D39u;
    h ^= h >> 15;
    return static_cast<float>(h & 0xFFFFFFu) / static_cast<float>(0xFFFFFFu);
}

} // This part of the code is for the namespace

bool builtFromPieces(PlatformType type) {
    return type != PlatformType::Crumbling && type != PlatformType::Cloud && type != PlatformType::Bounce;
}

void makeDecksThin(LevelDesc& level) {
    for (PlatformDesc& p : level.platforms) {
        if (!builtFromPieces(p.type)) {
            continue;
        }
        const float top = p.top();
        p.halfExtents.y = kDeckThickness * 0.5f;
        p.centre.y = top - p.halfExtents.y;
    }
}

std::vector<PlatformPiece> buildPlatformPieces(const PlatformDesc& platform, uint32_t salt) {
    std::vector<PlatformPiece> pieces;
    if (!builtFromPieces(platform.type)) {
        return pieces;
    }
    const glm::vec3 h = platform.halfExtents;
    uint32_t n = 0;

    // This part of the code - Planks running along X, side by side across Z, their tops level with the platform's
    // top. Each is a touch longer or shorter than the next and shifted a little, and every
    // third one sits a hair low, so the deck looks hand-built.
    const int planks = std::max(2, static_cast<int>(std::round(2.0f * h.z / kPlankSize.z)));
    const float width = 2.0f * h.z / static_cast<float>(planks);
    for (int i = 0; i < planks; ++i) {
        PlatformPiece p;
        const float jitterLength = (rand01(salt, n++) - 0.5f) * 0.1f;
        const float jitterShift = (rand01(salt, n++) - 0.5f) * 0.06f;
        const float sink = (i % 3 == 1) ? rand01(salt, n++) * 0.012f : 0.0f;
        p.size = {2.0f * h.x + 0.05f + jitterLength, 2.0f * h.y - sink, width - kPlankGap};
        p.offset = {jitterShift, -sink * 0.5f, -h.z + width * (static_cast<float>(i) + 0.5f)};
        p.tone = 0.82f + 0.3f * rand01(salt, n++);
        pieces.push_back(p);
    }
    return pieces;
}

} // This part of the code is for the namespace sr
