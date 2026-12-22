#pragma once
struct RenderSettings;

namespace Renderer
{
    void Init();
    void SetViewport(int w, int h);
    //  void Update(float dt);
    void Render();

    RenderSettings &GetRenderSettings();

} // namespace Renderer
