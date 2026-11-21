#pragma once

#include "enum.h"

namespace GLFW
{
    bool Init(WindowMode windowMode);
    bool WindowIsOpen();
    void PollEvents();
    void SwapBuffers();
    void Shutdown();
} // namespace GLFW
