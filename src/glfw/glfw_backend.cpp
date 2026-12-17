#include "glfw_backend.h"
#include "glad.h"
#include <GLFW/glfw3.h>
#include <iostream>
#include "renderer.h"

namespace GLFW
{
    const int WINDOW_WIDTH = 1400;
    const int WINDOW_HEIGHT = 1050;

    static GLFWwindow *s_window = nullptr;

    /// @brief remember: static as it should be private and used only here anyways
    /// @param window
    /// @param width
    /// @param height
    static void FramebufferSizeCallback(GLFWwindow *window, int width, int height)
    {
        Renderer::SetViewport(width, height);
    }

    bool Init(WindowMode windowMode)
    {
        if (!glfwInit())
        {
            std::cout << "Failed to initialise GLFW" << std::endl;
            return false;
        }
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

        // --AI--
        int width = WINDOW_WIDTH;
        int height = WINDOW_HEIGHT;
        GLFWmonitor *monitor = nullptr;
        if (windowMode == WindowMode::Fullscreen)
        {
            monitor = glfwGetPrimaryMonitor();
            const GLFWvidmode *mode = glfwGetVideoMode(monitor);
            width = mode->width;
            height = mode->height;
        }
        // --AI --

        s_window = glfwCreateWindow(width, height, "Graphics Course", monitor, nullptr);
        if (s_window == nullptr)
        {
            std::cout << "Failed to create GLFW window" << std::endl;
            glfwTerminate();
            return false;
        }
        glfwMakeContextCurrent(s_window);
        glfwSwapInterval(1);
        glfwSetFramebufferSizeCallback(s_window, FramebufferSizeCallback);
        return true;
    }

    bool WindowIsOpen()
    {
        return !glfwWindowShouldClose(s_window);
    }

    void PollEvents()
    {
        glfwPollEvents();
        if (glfwGetKey(s_window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(s_window, true);
        }
    }

    void SwapBuffers()
    {
        glfwSwapBuffers(s_window);
    }

    void Shutdown()
    {
        if (s_window != nullptr)
        {
            glfwDestroyWindow(s_window);
            s_window = nullptr;
        }
        glfwTerminate();
    }

    bool IsKeyDown(int key)
    {
        return glfwGetKey(s_window, key) == GLFW_PRESS;
    }

    bool IsMouseButtonDown(int button)
    {
        return glfwGetMouseButton(s_window, button) == GLFW_PRESS;
    }

    void GetCursorPos(double &x, double &y)
    {
        glfwGetCursorPos(s_window, &x, &y);
    }

    void SetCursorLocked(bool locked)
    {

        glfwSetInputMode(s_window, GLFW_CURSOR, locked ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);

       /*  if (glfwRawMouseMotionSupported())
            glfwSetInputMode(s_window, GLFW_RAW_MOUSE_MOTION, locked ? GLFW_TRUE : GLFW_FALSE); */
    }

    double GetTime()
    {
        return glfwGetTime();
    }


    GLFWwindow *GetWindow() { return s_window; }

} // namespace GLFW
