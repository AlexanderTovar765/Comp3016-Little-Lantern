#include "core/GLDebug.h"

#include <glad/glad.h>

#include <cstdio>

namespace sr {

namespace {

void APIENTRY onGLMessage(GLenum, GLenum type, GLuint id, GLenum severity, GLsizei, const GLchar* message, const void*) {
    if (severity == GL_DEBUG_SEVERITY_NOTIFICATION) {
        return; // This part of the code is for the too noisy issues (buffer usage hints etc.)
    }
    std::fprintf(stderr, "[GL %s %u] %s\n", type == GL_DEBUG_TYPE_ERROR ? "ERROR" : "warn", id, message);
}

} // This part of the code is for the namespace

void enableGLDebugOutput() {
    if (!GLAD_GL_VERSION_4_3 && !GLAD_GL_KHR_debug) {
        return; // This part of the code - OpenGL 4.1 (macOS) has no debug output
    }
    GLint flags = 0;
    glGetIntegerv(GL_CONTEXT_FLAGS, &flags);
    if (!(flags & GL_CONTEXT_FLAG_DEBUG_BIT)) {
        return;
    }
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS); // This part of the code is for the report on the offending call, so breakpoints work
    glDebugMessageCallback(onGLMessage, nullptr);
    std::printf("OpenGL debug output enabled\n");
}

} // This part of the code is for the namespace sr
