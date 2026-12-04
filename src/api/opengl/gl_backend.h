#pragma once
#include "types.h"

namespace OpenGLBackend
{
    bool Init();
    void UploadVertexData(const std::vector<Vertex> &vertices, const std::vector<uint32_t> &indices);
    void DestroyVertexData(); //maybe not needed
    unsigned int GetVAO();
    void Shutdown();
} // namespace OpenGLBackend
