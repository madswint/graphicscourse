#include "renderer.h"
#include "gl_renderer.h"

namespace Renderer
{
    void SetViewport(int w, int h)
    {
        OpenGLRenderer::SetViewport(w, h);
    }

    void Render()
    {
        OpenGLRenderer::Clear(0.6f, 0.8f, 1.0f, 1.0f);
    }

} // namespace Renderer
