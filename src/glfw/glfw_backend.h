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

    bool IsKeyDown(int key);         
    bool IsMouseButtonDown(int button); 
    void GetCursorPos(double &x, double &y);
    void SetCursorLocked(bool locked); 
    double GetTime();  

    GLFWwindow *GetWindow();

} // namespace GLFW
