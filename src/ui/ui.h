#pragma once

struct GLFWwindow;
struct Camera;

namespace UI
{
    void Init(GLFWwindow *window);
    void BeginFrame();
    void DrawUI(Camera &camera);
    void EndFrame();
    void Shutdown();
}