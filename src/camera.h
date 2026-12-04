#pragma once
#include <glm.hpp>
#include "operations.h"
#include "enum.h"


struct Camera
{
    // camera pose (shared between projection modes!)
    glm::vec3 eye    = glm::vec3(3.0f, 2.0f, 6.0f); 
    glm::vec3 target = glm::vec3(0.0f, 0.5f, 0.0f); // should not be equal to eye position..
    glm::vec3 up     = glm::vec3(0.0f, 1.0f, 0.0f); //nonzero! or cross product = 0 and r = 0
        // also cant be parallel to view direction since the right vector is cxross product of view dir and up
    ProjectionMode mode = ProjectionMode::CustomEdges;

    // selectable edges
    float l = -1.0f, r = 1.0f, b = -0.75f, t = 0.75f;

    // non-selectable edges (fov mode)
    float fov_y = 41.11f;          
    float aspect = 800.0f / 600.0f;

    // shared clipping dist
    float n = 1.0f, f = 10.0f;

    glm::mat4 GetView() 
    {
        return Operations::LookAt(eye, target, up);
    }

    glm::mat4 GetProjection() 
    {
        if (mode == ProjectionMode::CustomEdges)
            return Operations::Frustum(l, r, b, t, n, f);
        return Operations::Perspective(glm::radians(fov_y), aspect, n, f);
    }
};