#pragma once
#include "core/Input.h"

#include <glm/glm.hpp>
#include <string>

struct GLFWwindow;

namespace sr {

struct WindowConfig {
    int width = 1280;
    int height = 720;
    std::string title = "Skyward Ruins";
    bool vsync = true;
    bool fullscreen = false;
    bool visible = true;
    int msaaSamples = 4;
    bool forceGL41 = false; // This part of the code - skip 4.5 and use the OpenGL 4.1 path (what macOS supports), for testing it on Windows
};

// This part of the code is for the RAII wrapper around a GLFW window + OpenGL 4.5 core context.
// (Mac support: if 4.5 isn't available it falls back to a 4.1 core context, the newest
// macOS has; see Mesh::drawInstanced and the shader loader for the two places that differ.)
// Creating it also loads the OpenGL functions with GLAD.
class Window {
public:
    explicit Window(const WindowConfig& config);
    ~Window();
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool shouldClose() const;
    void requestClose();
    void pollEvents();
    void swapBuffers();
    void setTitle(const std::string& title);

    glm::ivec2 framebufferSize() const;
    float aspect() const;
    double time() const;

    void setMouseCaptured(bool captured);
    bool mouseCaptured() const { return m_mouseCaptured; }
    bool isFocused() const;

    Input& input() { return m_input; }

private:
    GLFWwindow* m_window = nullptr;
    Input m_input;
    bool m_mouseCaptured = false;
};

} // This part of the code is for the namespace sr
