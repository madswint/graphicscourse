#include "gl_backend.h"
#include "glad.h"
#include <GLFW/glfw3.h>
#include <iostream>
#include "gl_renderer.h"
namespace OpenGLBackend
{
    GLuint g_vao = 0;
    GLuint g_vbo = 0;
    GLuint g_ebo = 0;

    bool Init()
    {
        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        {
            std::cout << "Failed to initialize GLAD" << std::endl;
            return false;
        }

        OpenGLRenderer::Init();
        return true;
    }

    void UploadVertexData(const std::vector<Vertex> &vertices, const std::vector<uint32_t> &indices)
    {
        glGenVertexArrays(1, &g_vao);
        glGenBuffers(1, &g_vbo);
        glGenBuffers(1, &g_ebo);

        glBindVertexArray(g_vao); // record the setup below into this VAO

        glBindBuffer(GL_ARRAY_BUFFER, g_vbo);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, g_ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(uint32_t), indices.data(), GL_STATIC_DRAW);

        // Attribute 0: position, 3 floats at the start of each Vertex.
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)offsetof(Vertex, position));
        glEnableVertexAttribArray(0);

        // Attribute 1: normal, 3 floats following right after the position.
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)offsetof(Vertex, normal));
        glEnableVertexAttribArray(1);

        glBindVertexArray(0); // stop recording
    }

    unsigned int GetVAO() { return g_vao; }

    void Shutdown()
    {
        OpenGLRenderer::Shutdown();
    }
} // namespace OpenGLBackend
