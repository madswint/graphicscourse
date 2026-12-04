#pragma once
#include <glm.hpp>

// forward declaration
struct GameObject;

namespace OpenGLRenderer
{
    void Init();

    void SetViewport(int w, int h);
    void Clear(float r, float g, float b, float a);
    void Draw(const GameObject &go, const glm::mat4 &view, const glm::mat4 &projection);
    void Shutdown();
} // namespace OpenGLRenderer
