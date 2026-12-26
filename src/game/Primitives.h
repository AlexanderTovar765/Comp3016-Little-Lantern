#pragma once
#include <glm/glm.hpp>

#include <cstdint>
#include <vector>

namespace sr {

class PerlinNoise;

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 uv;
};

// This part of the code is for the CPU-side geometry. gfx/Mesh uploads it to the GPU; keeping it separate means
// generation can be unit-tested without an OpenGL context.
struct MeshData {
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;
};

namespace primitives {

// This part of the code is for the cube spanning [-1, 1] on every axis with per-face normals (scale by half-extents).
MeshData cube();

// This part of the code - A box with chamfered (bevelled) edges and corners, centred on the origin. `half` is half
// its size on each axis and `bevel` how much is cut off each edge, in the same units.
// Flat faces have UVs 0..1 across them; the narrow bevel faces catch the light, so the
// edges read clearly (planks and bricks, cosy pass).
MeshData chamferedBox(const glm::vec3& half, float bevel);

// This part of the code - Flat square on the XZ plane centred on the origin, facing +Y.
MeshData plane(float size, int subdivisions);

// This part of the code - Height of the procedural terrain at world (x, z).
float terrainHeight(const PerlinNoise& noise, float x, float z, float heightScale);

// This part of the code - Grid of (resolution x resolution) quads, `size` units wide, centred on the origin.
MeshData terrain(const PerlinNoise& noise, int resolution, float size, float heightScale);

} // This part of the code is for the namespace primitives
} // This part of the code is for the namespace sr
