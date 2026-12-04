#include "renderer.h"
#include "gl_renderer.h"
#include "asset_manager.h"
#include "camera.h"
#include "ui.h"
namespace Renderer
{
    Camera s_camera;
    std::vector<GameObject> s_scene;

    Camera &GetCamera() { return s_camera; }

    void Init()
    {
        for (int i = 0; i < 5; ++i)
        {
            for (int j = 0; j < 5; ++j)
            {
                for (int k = 0; k < 5; ++k)
                {
                    GameObject go;
                    go.mesh = AssetManager::GetMeshByName("Cube");
                    go.position = glm::vec3(i * 1.5f, j * 1.5f, k * 1.5f);
                    s_scene.push_back(go);
                }
            }
        }
    }

    void SetViewport(int w, int h)
    {
        OpenGLRenderer::SetViewport(w, h);
    }

    void Render()
    {
        OpenGLRenderer::Clear(0.6f, 0.8f, 1.0f, 1.0f);

        for (auto &go : s_scene)
        {
            OpenGLRenderer::Draw(go, s_camera.GetView(), s_camera.GetProjection());
        }

        UI::DrawUI(s_camera);
    }

} // namespace Renderer
