#include "trace_vertex.h"
#include <glm.hpp>
#include <iostream>

namespace TraceVertex
{

    // I assume we must implement this ourselves despite glm having glm::translate
    glm::mat4 Translate(const glm::vec3 &off)
    {
        glm::mat4 matrix(1.0f);
        matrix[3] = glm::vec4(off, 1.0f); // [3] = 4th column
        return matrix;
    }

    void PrintVector(const char *name, const glm::vec4 &v)
    {
        printf("%s (%9.4f, %9.4f, %9.4f, %9.4f)\n", name, v.x, v.y, v.z, v.w);
    }

    // row by row so it looks like a regular on paper
    void PrintMatrix(const char *name, const glm::mat4 &m)
    {
        printf("%s =\n", name);
        for (int row = 0; row < 4; ++row)
            printf("  [%9.4f %9.4f %9.4f %9.4f]\n", m[0][row], m[1][row], m[2][row], m[3][row]);
    }

    void ComputeAndPrint()
    {
        const int width = 800;
        const int height = 600;

        glm::vec4 pModel(0.0f, 0.0f, 0.0f, 1.0f);

        PrintVector("M", pModel);
    }

} // namespace TraceVertex
