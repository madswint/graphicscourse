#include "gl_renderer.h"
#include "glad.h"
#include "shader.h"
#include <memory>
#include "gl_backend.h"
#include "operations.h"

namespace OpenGLRenderer
{

    static std::unique_ptr<Shader> g_shaders;

    void Init()
    {
        glEnable(GL_DEPTH_TEST);

        g_shaders = std::make_unique<Shader>("res/shaders/geometry.vs", "res/shaders/geometry.fs");
    }


    void Draw(const GameObject &go, const glm::mat4 &view, const glm::mat4 &projection)
    {
        glm::mat4 model = Operations::Translate(go.position);

        glBindVertexArray(OpenGLBackend::GetVAO());
        g_shaders->use();
        g_shaders->setMat4("model", model);
        g_shaders->setMat4("view", view);
        g_shaders->setMat4("projection", projection);
        g_shaders->setVec3("color", glm::vec3(1.0f, 0.4f, 0.2f));

        glDrawElementsBaseVertex(GL_TRIANGLES, go.mesh->indexCount, GL_UNSIGNED_INT, (void *)(go.mesh->baseIndex * sizeof(uint32_t)), go.mesh->baseVertex);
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
