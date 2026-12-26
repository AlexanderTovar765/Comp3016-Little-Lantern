#include "game/Primitives.h"

#include <algorithm>
#include "util/Noise.h"

#include <cmath>

namespace sr::primitives {

MeshData cube() {
    MeshData mesh;
    // This part of the code is for each face: normal, and the two in-plane axes used to build its corners.
    struct Face { glm::vec3 n, u, v; };
    const Face faces[6] = {
        {{ 1, 0, 0}, { 0, 0,-1}, {0, 1, 0}},
        {{-1, 0, 0}, { 0, 0, 1}, {0, 1, 0}},
        {{ 0, 1, 0}, { 1, 0, 0}, {0, 0,-1}},
        {{ 0,-1, 0}, { 1, 0, 0}, {0, 0, 1}},
        {{ 0, 0, 1}, { 1, 0, 0}, {0, 1, 0}},
        {{ 0, 0,-1}, {-1, 0, 0}, {0, 1, 0}},
    };
    for (const Face& f : faces) {
        const auto base = static_cast<uint32_t>(mesh.vertices.size());
        const glm::vec2 corners[4] = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
        for (const glm::vec2& c : corners) {
            Vertex vtx;
            vtx.position = f.n + f.u * c.x + f.v * c.y;
            vtx.normal = f.n;
            vtx.uv = (c + 1.0f) * 0.5f;
            mesh.vertices.push_back(vtx);
        }
        // This part of the code is for the counter-clockwise when viewed from outside.
        mesh.indices.insert(mesh.indices.end(), {base, base + 1, base + 2, base, base + 2, base + 3});
    }
    return mesh;
}

MeshData chamferedBox(const glm::vec3& half, float bevel) {
    MeshData mesh;
    const float b = std::min(bevel, 0.45f * std::min(half.x, std::min(half.y, half.z)));
    const glm::vec3 in = half - glm::vec3(b); // This part of the code - the box with the bevels cut off
    // This part of the code - Adds a flat polygon (3 or 4 corners) facing `n`, wound counter-clockwise seen from outside.
    const auto polygon = [&](std::vector<glm::vec3> pts, const glm::vec3& n, bool faceUv, int ua, int va) {
        const glm::vec3 a = pts[0], c = pts[2];
        if (glm::dot(glm::cross(pts[1] - a, c - a), n) < 0.0f) {
            std::reverse(pts.begin(), pts.end());
        }
        const auto base = static_cast<uint32_t>(mesh.vertices.size());
        for (const glm::vec3& p : pts) {
            Vertex v;
            v.position = p;
            v.normal = n;
            v.uv = faceUv ? glm::vec2((p[ua] / half[ua] + 1.0f) * 0.5f, (p[va] / half[va] + 1.0f) * 0.5f) : glm::vec2(0.0f);
            mesh.vertices.push_back(v);
        }
        for (uint32_t i = 1; i + 1 < pts.size(); ++i) {
            mesh.indices.insert(mesh.indices.end(), {base, base + i, base + i + 1});
        }
    };
    // This part of the code - 6 faces: each a rectangle the size of the inner box, pushed out to the full size.
    for (int axis = 0; axis < 3; ++axis) {
        const int ua = (axis + 1) % 3, va = (axis + 2) % 3;
        for (float s : {-1.0f, 1.0f}) {
            glm::vec3 n(0.0f);
            n[axis] = s;
            std::vector<glm::vec3> pts;
            for (const glm::vec2 c : {glm::vec2(-1, -1), glm::vec2(1, -1), glm::vec2(1, 1), glm::vec2(-1, 1)}) {
                glm::vec3 p(0.0f);
                p[axis] = s * half[axis];
                p[ua] = c.x * in[ua];
                p[va] = c.y * in[va];
                pts.push_back(p);
            }
            polygon(pts, n, true, ua, va);
        }
    }
    // This part of the code - 12 edges: a thin slanted strip between each pair of neighbouring faces.
    for (int axis = 0; axis < 3; ++axis) { // This part of the code - the axis the edge runs along
        const int a1 = (axis + 1) % 3, a2 = (axis + 2) % 3;
        for (float s1 : {-1.0f, 1.0f}) {
            for (float s2 : {-1.0f, 1.0f}) {
                std::vector<glm::vec3> pts;
                for (float e : {-1.0f, 1.0f}) {
                    glm::vec3 p(0.0f);
                    p[axis] = e * in[axis];
                    p[a1] = s1 * half[a1];
                    p[a2] = s2 * in[a2];
                    pts.push_back(p);
                }
                for (float e : {1.0f, -1.0f}) {
                    glm::vec3 p(0.0f);
                    p[axis] = e * in[axis];
                    p[a1] = s1 * in[a1];
                    p[a2] = s2 * half[a2];
                    pts.push_back(p);
                }
                glm::vec3 n(0.0f);
                n[a1] = s1;
                n[a2] = s2;
                polygon(pts, glm::normalize(n), false, 0, 0);
            }
        }
    }
    // This part of the code - 8 corners: a small triangle where three bevels meet.
    for (float sx : {-1.0f, 1.0f}) {
        for (float sy : {-1.0f, 1.0f}) {
            for (float sz : {-1.0f, 1.0f}) {
                const glm::vec3 s(sx, sy, sz);
                std::vector<glm::vec3> pts = {s * glm::vec3(half.x, in.y, in.z), s * glm::vec3(in.x, half.y, in.z),
                                              s * glm::vec3(in.x, in.y, half.z)};
                polygon(pts, glm::normalize(s), false, 0, 0);
            }
        }
    }
    return mesh;
}

MeshData plane(float size, int subdivisions) {
    MeshData mesh;
    const int n = subdivisions;
    for (int z = 0; z <= n; ++z) {
        for (int x = 0; x <= n; ++x) {
            const float fx = static_cast<float>(x) / n;
            const float fz = static_cast<float>(z) / n;
            mesh.vertices.push_back({{(fx - 0.5f) * size, 0.0f, (fz - 0.5f) * size}, {0, 1, 0}, {fx, fz}});
        }
    }
    for (int z = 0; z < n; ++z) {
        for (int x = 0; x < n; ++x) {
            const uint32_t i0 = z * (n + 1) + x;
            const uint32_t i1 = i0 + 1;
            const uint32_t i2 = i0 + (n + 1);
            const uint32_t i3 = i2 + 1;
            mesh.indices.insert(mesh.indices.end(), {i0, i2, i1, i1, i2, i3});
        }
    }
    return mesh;
}

float terrainHeight(const PerlinNoise& noise, float x, float z, float heightScale) {
    // This part of the code - Broad rolling hills plus sharper "ridged" detail for mountains.
    const float hills = noise.fbm(x * 0.008f, z * 0.008f, 5);
    const float ridge = 1.0f - std::abs(noise.fbm(x * 0.02f + 31.7f, z * 0.02f - 12.3f, 4));
    return heightScale * (hills + 0.35f * ridge * ridge);
}

MeshData terrain(const PerlinNoise& noise, int resolution, float size, float heightScale) {
    MeshData mesh = plane(size, resolution);
    const float eps = size / resolution;
    for (Vertex& v : mesh.vertices) {
        const float x = v.position.x;
        const float z = v.position.z;
        v.position.y = terrainHeight(noise, x, z, heightScale);
        // This part of the code - Normal from central differences of the height function.
        const float hl = terrainHeight(noise, x - eps, z, heightScale);
        const float hr = terrainHeight(noise, x + eps, z, heightScale);
        const float hd = terrainHeight(noise, x, z - eps, heightScale);
        const float hu = terrainHeight(noise, x, z + eps, heightScale);
        v.normal = glm::normalize(glm::vec3(hl - hr, 2.0f * eps, hd - hu));
        v.uv *= size / 8.0f; // This part of the code - detail texture repeats every 8 units
    }
    return mesh;
}

} // This part of the code is for the namespace sr::primitives
