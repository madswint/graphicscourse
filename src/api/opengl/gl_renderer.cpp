#include "gl_renderer.h"
#include "glad.h"
#include "shader.h"
#include <memory>
#include "gl_backend.h"
#include "operations.h"
#include "renderer.h"

namespace OpenGLRenderer
{

    static std::unique_ptr<Shader> g_shaders;

    static const int MAX_LIGHTS = 4;

    void Init()
    {
        glEnable(GL_DEPTH_TEST);

        g_shaders = std::make_unique<Shader>("res/shaders/geometry.vs", "res/shaders/geometry.fs");
    }

    void SetDepthTest(bool enabled)
    {
        if (enabled)
            glEnable(GL_DEPTH_TEST);
        else
            glDisable(GL_DEPTH_TEST);
    }

    void Draw(const GameObject &go, const glm::mat4 &view, const glm::mat4 &projection, const std::vector<Light> &lights, bool edgePass)
    {
        glm::mat4 model = Operations::Translate(go.position);

        // RTR4 Eq. 5.20-5.21. Computing these on CPU inhstea of once per fragment on GPU, as they only depend on object colour
        glm::vec3 cCool = glm::vec3(0.0f, 0.0f, 0.55f) + 0.25f * go.color;
        glm::vec3 cWarm = glm::vec3(0.3f, 0.3f, 0.0f) + 0.25f * go.color;
        glm::vec3 fUnlit = 0.5f * cCool;

        // we need the eyepos for the shading to function. Instead of passing it directly we can just take the inverse of the view matrix (since the view matrix moves the eye to the origin; the inverse would move origin to eye)
        //  the translation column of the inverse must then be the camera eye pos

        glm::vec3 eyePos = glm::vec3(glm::inverse(view)[3]); // on second thought maybe this is expensive being fcalled every frame?

        glBindVertexArray(OpenGLBackend::GetVAO());
        g_shaders->use();
        g_shaders->setMat4("model", model);
        g_shaders->setMat4("view", view);
        g_shaders->setMat4("projection", projection);
        g_shaders->setMat3("normalMatrix", Operations::NormalMatrix(model)); // this is new to me. I normally compute this on GPU as I learned through LearnOpenGL, but through AI I learned that doing it on the CPU is better
                                                                             //  since this operation computes it only once per object while on the GPU, its once per vertex (with inverse(model)*normal)
        g_shaders->setVec3("color", go.color);
        g_shaders->setVec3("eyePos", eyePos);
        g_shaders->setVec3("fUnlit", fUnlit);
        g_shaders->setVec3("warmColor", cWarm);

        int count = std::min((int)lights.size(), MAX_LIGHTS);
        g_shaders->setInt("lightCount", count);
        for (int i = 0; i < count; ++i)
        {
            // every member of every array element found by its full name "lights[0].position", "lights[0].color"
            std::string idx = "lights[" + std::to_string(i) + "]";
            g_shaders->setVec3(idx + ".position", lights[i].position);
            g_shaders->setVec3(idx + ".color", lights[i].color);
        }

        
        RenderSettings &settings = Renderer::GetRenderSettings();
        g_shaders->setBool("edgePass", edgePass);
        g_shaders->setVec3("edgeColor", settings.edgeColor);

        if (edgePass)
        {
            // rasterize each triangle's 3 edges as lines instead of filling it
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        }
        else if (settings.wireframe && settings.polygonOffset)
        {
            glEnable(GL_POLYGON_OFFSET_FILL);
            glPolygonOffset(settings.offsetFactor, settings.offsetUnits);
        }

        glDrawElementsBaseVertex(GL_TRIANGLES, go.mesh->indexCount, GL_UNSIGNED_INT, (void *)(go.mesh->baseIndex * sizeof(uint32_t)), go.mesh->baseVertex);

        // back to normal, so the next draw (and ImGui) gets filled triangles without offset
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glDisable(GL_POLYGON_OFFSET_FILL);
    }

    void SetViewport(int w, int h)
    {
        glViewport(0, 0, w, h);
    }

    void Clear(float r, float g, float b, float a)
    {
        glClearColor(r, g, b, a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void Shutdown() // maybe doesnt matter for this
    {
        glDeleteProgram(g_shaders->ID);
        g_shaders.reset();
    }

} // namespace OpenGLRenderer
