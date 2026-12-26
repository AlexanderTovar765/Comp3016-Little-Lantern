#pragma once
#include <cstdint>
#include <vector>

#include <glm/glm.hpp>

#include "game/LevelGenerator.h"

namespace sr {

// This part of the code - Cosy pass: platforms built from real geometry instead of a painted box. Each platform
// is a single deck of thick, separate wooden planks, like a little raft floating above
// the clouds. Every plank in a level is an instance of one plank mesh, so they all draw
// in one instanced draw call however many there are.
//
// This works out where each plank goes, relative to the platform's centre. No OpenGL,
// so it is unit-tested.

// This part of the code - The size the plank mesh is built at. Each plank is scaled from this to fit its
// platform exactly, so the scaling stays close to 1 and the bevels stay even.
constexpr glm::vec3 kPlankSize{1.0f, 0.22f, 0.3f}; // This part of the code - length (x), thickness (y), width (z)
constexpr float kPlankGap = 0.03f;                 // This part of the code - gap between neighbouring planks
constexpr float kPlankBevel = 0.03f;
constexpr float kDeckThickness = kPlankSize.y;     // This part of the code - how tall a plank platform's collision box is

struct PlatformPiece {
    glm::vec3 offset{0.0f}; // This part of the code - centre of the plank, relative to the platform's centre
    glm::vec3 size{1.0f};   // This part of the code - full size: length (x), thickness (y), width (z)
    float tone = 1.0f;      // This part of the code - small brightness variation, so no two planks look the same
};

// This part of the code - Platform types built from planks. Crumbling platforms are crates, cloud platforms are
// fluffy clouds and bounce pads are trampolines, so they are drawn differently.
bool builtFromPieces(PlatformType type);

// This part of the code - Makes every plank platform exactly one plank thick, so what you see is what you can
// stand on and bump into. The top of each platform stays where it was, so every jump
// the generator worked out (which only uses the tops) is unchanged.
void makeDecksThin(LevelDesc& level);

// This part of the code - The planks for one platform. `salt` makes each platform's variation different
// (the game passes the level seed mixed with the platform's index).
std::vector<PlatformPiece> buildPlatformPieces(const PlatformDesc& platform, uint32_t salt);

} // This part of the code is for the namespace sr
