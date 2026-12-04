#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include "types.h"

namespace AssetManager
{
    void Init(); // creates the built-in meshes

    // Appends the mesh data to the shared arrays. Returns the mesh index
    int CreateMesh(const std::string &name,const std::vector<Vertex> &vertices, const std::vector<uint32_t> &indices);

    Mesh *GetMeshByName(const std::string &name);

    const std::vector<Vertex> &GetVertices();
    const std::vector<uint32_t> &GetIndices();
} // namespace AssetManager