#pragma once

#include "enum.h"

struct GLFWwindow;
namespace GLFW
{
    bool Init(WindowMode windowMode);
    bool WindowIsOpen();
    void PollEvents();
    void SwapBuffers();
    void Shutdown();

    GLFWwindow *GetWindow();

} // namespace GLFW
