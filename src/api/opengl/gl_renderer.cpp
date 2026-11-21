#include "gl_renderer.h"
#include "glad.h"

namespace OpenGLRenderer
{
    void SetViewport(int w, int h)
    {
        glViewport(0, 0, w, h);
    }

    void Clear(float r, float g, float b, float a)
    {
        glClearColor(r, g, b, a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }
} // namespace OpenGLRenderer
