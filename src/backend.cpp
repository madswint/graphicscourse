#include "backend.h"
#include "glfw/glfw_backend.h"
#include "api/opengl/gl_backend.h"

namespace Backend
{
    bool Init(WindowMode windowMode)
    {
        if (!GLFW::Init(windowMode))
        {
            return false;
        }
        if (!OpenGLBackend::Init())
        {
            GLFW::Shutdown();
            return false;
        }
        return true;
    }

    bool WindowIsOpen()
    {
        return GLFW::WindowIsOpen();
    }

    void BeginFrame()
    {
        GLFW::PollEvents();
    }

    void EndFrame()
    {
        GLFW::SwapBuffers();
    }

    void Shutdown()
    {
        GLFW::Shutdown();
    }
}
