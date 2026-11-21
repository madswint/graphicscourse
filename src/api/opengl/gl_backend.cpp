#include "gl_backend.h"
#include "glad.h"
#include <GLFW/glfw3.h>
#include <iostream>

namespace OpenGLBackend
{
    bool Init()
    {
        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        {
            std::cout << "Failed to initialize GLAD" << std::endl;
            return false;
        }
        return true;
    }
} // namespace OpenGLBackend
