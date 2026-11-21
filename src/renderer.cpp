#include "renderer.h"
#include "api/opengl/gl_renderer.h"

namespace Renderer
{
    void SetViewport(int w, int h)
    {
        OpenGLRenderer::SetViewport(w, h);
    }

    void Render()
    {
        OpenGLRenderer::Clear(0.2f, 0.3f, 0.3f, 1.0f);
    }

} // namespace Renderer
