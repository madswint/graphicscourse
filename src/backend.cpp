#include "backend.h"
#include "glfw_backend.h"
#include "gl_backend.h"
#include "asset_manager.h"
#include "ui.h"
#include "renderer.h"

namespace Backend
{

    double GetTime() { return GLFW::GetTime(); }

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

        AssetManager::Init();
        UI::Init(GLFW::GetWindow());
        Renderer::Init();
        return true;
    }

    bool WindowIsOpen()
    {
        return GLFW::WindowIsOpen();
    }

    void BeginFrame()
    {
        GLFW::PollEvents();
        UI::BeginFrame();
    }

    void EndFrame()
    {
        UI::EndFrame();
        GLFW::SwapBuffers();
    }

    void Shutdown()
    {
        UI::Shutdown();
        OpenGLBackend::Shutdown();
        GLFW::Shutdown();
    }

}
