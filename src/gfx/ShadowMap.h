#pragma once
#include <glad/glad.h>

namespace sr {

// This part of the code - Depth-only framebuffer rendered from the sun's point of view.
// The depth texture uses hardware depth comparison (sampler2DShadow), which
// gives bilinear-filtered PCF for free on every lookup.
class ShadowMap {
public:
    explicit ShadowMap(int size);
    ~ShadowMap();
    ShadowMap(const ShadowMap&) = delete;
    ShadowMap& operator=(const ShadowMap&) = delete;

    void beginWrite() const;  // This part of the code - binds the FBO and sets the viewport
    void bindTexture(GLuint unit) const;
    int size() const { return m_size; }

private:
    int m_size;
    GLuint m_fbo = 0;
    GLuint m_depth = 0;
};

} // This part of the code is for the namespace sr
