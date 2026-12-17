#pragma once
#include <glm.hpp>
#include <iostream>


struct Vertex
{
    glm::vec3 position;
    glm::vec3 normal;
};

// stores the mesh location in VBO & IBO
struct Mesh
{
    int32_t  baseVertex  = 0; // index of this mesh's first vertex in the shared vertex array
    uint32_t baseIndex   = 0; // position of this mesh's first index in the shared index array
    uint32_t vertexCount = 0;
    uint32_t indexCount  = 0;
    std::string name;
};

struct GameObject // remake to entities with light, camera, gameobject under one struct next
{
    std::string name;
    Mesh *mesh;
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 rotation; //todo
    glm::vec3 scale;    //-"-
    glm::vec3 color = glm::vec3(1.0f, 0.4f, 0.2f);
};

 struct Light 
{
    glm::vec3 position = glm::vec3(3.0f, 2.5f, -3.0f); // world space
    glm::vec3 color    = glm::vec3(1.0f);              //
}; 