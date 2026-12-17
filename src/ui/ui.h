#pragma once
#include <vector>

struct GLFWwindow;
struct Camera;
struct GameObject;
struct Light;
namespace UI
{
    void Init(GLFWwindow *window);
    void BeginFrame();
    void DrawUI(Camera &camera, std::vector<GameObject> &scene, std::vector<Light> &lights);
    void EndFrame();
    void Shutdown();
}