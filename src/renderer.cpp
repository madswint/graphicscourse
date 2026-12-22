#include "renderer.h"
#include "gl_renderer.h"
#include "asset_manager.h"
#include "camera.h"
#include "ui.h"
namespace Renderer
{
    Camera camera;
    std::vector<GameObject> scene;
    std::vector<Light> lights = {Light()}; // make this a gameobject later??
    RenderSettings settings;

    Camera &GetCamera() { return camera; }
    RenderSettings &GetRenderSettings() { return settings; }

    void Init()
    {
        for (int i = 0; i < 2; ++i)
        {
            for (int j = 0; j < 2; ++j)
            {
                for (int k = 0; k < 2; ++k)
                {

                    GameObject go;
                    go.mesh = AssetManager::GetMeshByName("Cube");
                    go.name = "Cube";
                    if (k != 0)
                    {
                        go.color = glm::vec3(0.2f, 0.4f, 1.0f);
                        go.name = "Back Cube";
                    }
                    else
                    {
                        go.name = "Front Cube";
                    }

                    go.position = glm::vec3(i * 1.5f - .75f, j * 1.5f - .75f, k * -4.0f - 5.0f);
                    scene.push_back(go);
                }
            }
        }
        /*
                GameObject go;
                go.mesh = AssetManager::GetMeshByName("Cube");
                go.name = "Target Cube";
                go.color = glm::vec3(0.2f, 1.0f, 0.4f);
                go.position = camera.GetTarget();
                scene.push_back(go); */

        GameObject sphere;
        sphere.mesh = AssetManager::GetMeshByName("Sphere");
        sphere.name = "Sphere";
        sphere.position = glm::vec3(0.0f, -3.0f, -7.0f);
        sphere.color = glm::vec3(1.0f, 0.4f, 0.2f);   
        scene.push_back(sphere);
    }

    void SetViewport(int w, int h)
    {
        OpenGLRenderer::SetViewport(w, h);
    }

    void Render()
    {
        OpenGLRenderer::SetDepthTest(settings.depthTest);
        OpenGLRenderer::Clear(0.6f, 0.8f, 1.0f, 1.0f);

        glm::mat4 view = camera.GetView();
        glm::mat4 projection = camera.GetProjection();

        // reversing (or not) into new list (of pointers to avoid copying)
        std::vector<const GameObject*> order;
        for (const GameObject &go : scene)
            order.push_back(&go);
        if (settings.reverseDrawOrder)
            std::reverse(order.begin(), order.end());

        // default is all filled, shaded surfaces so the depth buffer holds the visible surface
        for (const GameObject* go : order)
            OpenGLRenderer::Draw(*go, view, projection, lights, false);

        // render wireframe on top if setting is set
        if (settings.wireframe)
        {
            for (const GameObject* go : order)
                OpenGLRenderer::Draw(*go, view, projection, lights, true);
        }

        UI::DrawUI(camera, scene, lights);
    }

} // namespace Renderer
