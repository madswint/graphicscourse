#pragma once
#include <glm.hpp>

// forward declaration
struct GameObject;
struct Light;

namespace OpenGLRenderer
{
    void Init();

    void SetViewport(int w, int h);
    void Clear(float r, float g, float b, float a);
    void Draw(const GameObject &go, const glm::mat4 &view, const glm::mat4 &projection, const std::vector<Light> &lights, bool edgePass);
    void SetDepthTest(bool enabled);
    void Shutdown();
} // namespace OpenGLRenderer
