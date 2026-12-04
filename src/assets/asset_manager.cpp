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

    void Init()
    {
        LoadCube();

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