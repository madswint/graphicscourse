#pragma once

#include <glm.hpp>

namespace Operations
{
    glm::mat4 Translate(const glm::vec3 &offset);

    // View matrix from eye position, target point and approximate up (RTR4 p. 67)
    glm::mat4 LookAt(const glm::vec3 &eye, const glm::vec3 &target, const glm::vec3 &upHint);

    // Perspective projection from the image window on the near plane (RTR4 Eq. 4.74)
    glm::mat4 Frustum(float l, float r, float b, float t, float n, float f);

    // Perspective projection from vertical field of view in radians
    //   aspect ratio (width / height) near and far (RTR4 Eq. 4.75)
    glm::mat4 Perspective(float fovy, float aspect, float n, float f);

    glm::mat3 NormalMatrix(const glm::mat4 &model);

}