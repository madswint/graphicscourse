#pragma once
#include <vector>

struct GLFWwindow;
struct Camera;
struct GameObject;

namespace UI
{
    void Init(GLFWwindow *window);
    void BeginFrame();
    void DrawUI(Camera &camera, std::vector<GameObject> &scene);
    void EndFrame();
    void Shutdown();
}