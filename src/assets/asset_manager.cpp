#include "asset_manager.h"
#include "gl_backend.h"

namespace AssetManager
{
    std::vector<Vertex> g_vertices;
    std::vector<uint32_t> g_indices;
    std::vector<Mesh> g_meshes;
    
 void LoadCube()
    {
        // premade, not mine:
        std::vector<Vertex> vertices = {
            // Back face (-z)
            {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}},
            {{ 0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}},
            {{ 0.5f,  0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}},
            {{-0.5f,  0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}},
            // Front face (+z)
            {{-0.5f, -0.5f,  0.5f}, {0.0f, 0.0f, 1.0f}},
            {{ 0.5f, -0.5f,  0.5f}, {0.0f, 0.0f, 1.0f}},
            {{ 0.5f,  0.5f,  0.5f}, {0.0f, 0.0f, 1.0f}},
            {{-0.5f,  0.5f,  0.5f}, {0.0f, 0.0f, 1.0f}},
            // Left face (-x)
            {{-0.5f, -0.5f,  0.5f}, {-1.0f, 0.0f, 0.0f}},
            {{-0.5f, -0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}},
            {{-0.5f,  0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}},
            {{-0.5f,  0.5f,  0.5f}, {-1.0f, 0.0f, 0.0f}},
            // Right face (+x)
            {{ 0.5f, -0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}},
            {{ 0.5f, -0.5f,  0.5f}, {1.0f, 0.0f, 0.0f}},
            {{ 0.5f,  0.5f,  0.5f}, {1.0f, 0.0f, 0.0f}},
            {{ 0.5f,  0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}},
            // Bottom face (-y)
            {{-0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}},
            {{ 0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}},
            {{ 0.5f, -0.5f,  0.5f}, {0.0f, -1.0f, 0.0f}},
            {{-0.5f, -0.5f,  0.5f}, {0.0f, -1.0f, 0.0f}},
            // Top face (+y)
            {{-0.5f,  0.5f,  0.5f}, {0.0f, 1.0f, 0.0f}},
            {{ 0.5f,  0.5f,  0.5f}, {0.0f, 1.0f, 0.0f}},
            {{ 0.5f,  0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}},
            {{-0.5f,  0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}},
        };

        std::vector<uint32_t> indices = {
            0, 3, 2,    2, 1, 0,    // back
            4, 5, 6,    6, 7, 4,    // front
            8, 11, 10,  10, 9, 8,   // left
            12, 15, 14, 14, 13, 12, // right
            16, 17, 18, 18, 19, 16, // bottom
            20, 21, 22, 22, 23, 20, // top
        };

        CreateMesh("Cube", vertices, indices);
    }

  /// @brief AI MADE SPHERE
  /// @param stacks 
  /// @param slices 
  void LoadSphere(int stacks, int slices)
    {
        const float PI = 3.14159265358979f;
        std::vector<Vertex> vertices;
        std::vector<uint32_t> indices;

        // north pole: index 0. On a unit sphere the outward normal equals the position.
        vertices.push_back({{0.0f, 1.0f, 0.0f}, {0.0f, 1.0f, 0.0f}});

        // the rings in between: ring i (1 .. stacks-1) has `slices` vertices
        for (int i = 1; i < stacks; ++i)
        {
            float phi = PI * (float)i / (float)stacks; // angle down from the north pole (0..PI)
            for (int j = 0; j < slices; ++j)
            {
                float theta = 2.0f * PI * (float)j / (float)slices; // angle around the y axis (0..2PI)
                glm::vec3 p(std::sin(phi) * std::cos(theta),
                            std::cos(phi),
                            std::sin(phi) * std::sin(theta));
                vertices.push_back({p, p}); // position and normal are the same vector
            }
        }

        // south pole: last index
        uint32_t south = (uint32_t)vertices.size();
        vertices.push_back({{0.0f, -1.0f, 0.0f}, {0.0f, -1.0f, 0.0f}});

        // index of ring i, wedge j. j % slices wraps the last wedge around to the first.
        auto ring = [slices](int i, int j) -> uint32_t
        {
            return 1u + (uint32_t)((i - 1) * slices + (j % slices));
        };

        // All triangles counter-clockwise seen from outside (OpenGL's default front face).
        for (int j = 0; j < slices; ++j)
        {
            indices.insert(indices.end(), {0u, ring(1, j + 1), ring(1, j)});                      // top cap
            indices.insert(indices.end(), {south, ring(stacks - 1, j), ring(stacks - 1, j + 1)}); // bottom cap
        }
        for (int i = 1; i < stacks - 1; ++i)
        {
            for (int j = 0; j < slices; ++j)
            {
                uint32_t a = ring(i, j), d = ring(i, j + 1);         // upper ring
                uint32_t b = ring(i + 1, j), c = ring(i + 1, j + 1); // lower ring
                indices.insert(indices.end(), {a, d, c, a, c, b});   // two triangles per quad
            }
        }

        CreateMesh("Sphere", vertices, indices);
    }
   
    void Init()
    {
        LoadCube();
        LoadSphere(24, 48);

        //abstract this better
        OpenGLBackend::UploadVertexData(AssetManager::GetVertices(), AssetManager::GetIndices());
    }

    int CreateMesh(const std::string &name,const std::vector<Vertex> &vertices, const std::vector<uint32_t> &indices)
    {
        Mesh mesh;
        mesh.name = name;
        mesh.baseVertex = (int32_t)g_vertices.size(); // starts where the shared array currently ends
        mesh.baseIndex = (uint32_t)g_indices.size();
        mesh.vertexCount = (uint32_t)vertices.size();
        mesh.indexCount = (uint32_t)indices.size();

        // Append this mesh's data to the end of the shared arrays.
        g_vertices.insert(g_vertices.end(), vertices.begin(), vertices.end());
        g_indices.insert(g_indices.end(), indices.begin(), indices.end());

        g_meshes.push_back(mesh);

        return (int)g_meshes.size() - 1;
    }

    Mesh *GetMeshByName(const std::string &name)
    {
        for (Mesh &mesh : g_meshes)
        {
            if (mesh.name == name)
                return &mesh;
        }

        std::cout << "Mesh not found" << std::endl;
        return nullptr;
    }

    const std::vector<Vertex> &GetVertices() { return g_vertices; }
    const std::vector<uint32_t> &GetIndices() { return g_indices; }

   
} // namespace AssetManager