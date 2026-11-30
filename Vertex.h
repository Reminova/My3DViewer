#pragma once

#include <glm/glm.hpp>

struct Vertex
{
    glm::vec3 position; // координати вершини (x, y, z)
    glm::vec3 normal;   // нормаль (для освітлення)
    glm::vec3 color;    // колір RGB
};
