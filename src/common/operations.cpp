#include "operations.h"

namespace Operations
{
    // remember... glm indexes with [column,row] but book does [row,column]
    glm::mat4 Translate(const glm::vec3 &offset)
    {
        glm::mat4 matrix(1.0f); // identity matrix
        matrix[3] = glm::vec4(offset, 1.0f);
        return matrix;
    }

    glm::mat4 LookAt(const glm::vec3 &cameraPos, const glm::vec3 &target, const glm::vec3 &worldUp)
    {
        // p. 67 RTR4

        glm::vec3 v = glm::normalize(cameraPos - target); // note: target to camera not other way around

        // we negate this to conform with rtr4 way of doing it, (c - target) instead of (target - c)
        glm::vec3 r = glm::normalize(-glm::cross(v, worldUp));

        // camera's up:
        glm::vec3 u = glm::cross(v, r);

        // glm indexes with [column,row] but book does [row,column]
        // p. 67 RTR4 Eq. 4.20:
        glm::mat4 matrix(1.0f);
        matrix[0][0] = r.x;
        matrix[1][0] = r.y;
        matrix[2][0] = r.z;
        matrix[0][1] = u.x;
        matrix[1][1] = u.y;
        matrix[2][1] = u.z;
        matrix[0][2] = v.x;
        matrix[1][2] = v.y;
        matrix[2][2] = v.z;

        matrix[3][0] = -glm::dot(cameraPos, r);
        matrix[3][1] = -glm::dot(cameraPos, u);
        matrix[3][2] = -glm::dot(cameraPos, v);
        return matrix;
    }

    glm::mat4 Frustum(float l, float r, float b, float t, float n, float f)
    {
        glm::mat4 matrix(0.0f);

        // p. 99, Eq. 4.74 RTR4:
        // glm indexes with [column,row] but book does [row,column]
        matrix[0][0] = 2.0f * n / (r - l);
        matrix[1][1] = 2.0f * n / (t - b);
        matrix[2][0] = (r + l) / (r - l); // zero if symmetric
        matrix[2][1] = (t + b) / (t - b); // zero if symmetric
        matrix[2][2] = -(f + n) / (f - n);
        matrix[3][2] = -2.0f * f * n / (f - n);
        matrix[2][3] = -1.0f;
        return matrix;
    }

    glm::mat4 Perspective(float fov_y, float aspect_ratio, float n, float f)
    {
        // p. 99, Eq. 4.75

        // c = 1 / tan(phi/2)
        float c = 1.0f / std::tan(fov_y / 2.0f);
        glm::mat4 matrix(0.0f);

        // a = aspect ratio
        // glm indexes with [column,row] but book does [row,column]
        matrix[0][0] = c / aspect_ratio;
        matrix[1][1] = c;
        matrix[2][2] = -(f + n) / (f - n);
        matrix[3][2] = -2.0f * f * n / (f - n);
        matrix[2][3] = -1.0f;
        return matrix;
    }

    glm::mat3 NormalMatrix(const glm::mat4 &model)
    {
        // dropping translation column since normals are directions with glm::mat3(model)
        return glm::transpose(glm::inverse(glm::mat3(model)));
    }
}