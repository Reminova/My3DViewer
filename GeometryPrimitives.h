#pragma once

#include <vector>
#include "Vertex.h"

namespace GeometryPrimitives
{
    // Куб зі стороною 1 з центром в (0,0,0): 12 трикутників = 36 вершин
    std::vector<Vertex> createCubeVertices();

    // Чотирикутна піраміда: основа - квадрат 1x1 (y = -0.5), вершина (0, 0.5, 0).
    // 4 бічні трикутні грані + основа (2 трикутники) = 6 трикутників = 18 вершин
    std::vector<Vertex> createPyramidVertices();
}
