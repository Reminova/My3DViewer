#include "GeometryPrimitives.h"

#include <glm/glm.hpp>

namespace GeometryPrimitives
{
    std::vector<Vertex> createCubeVertices()
    {
        std::vector<Vertex> cubeVertices;
        cubeVertices.reserve(36);

        const glm::vec3 positions[] = {
            {-0.5f, -0.5f, -0.5f}, // 0
            { 0.5f, -0.5f, -0.5f}, // 1
            { 0.5f,  0.5f, -0.5f}, // 2
            {-0.5f,  0.5f, -0.5f}, // 3
            {-0.5f, -0.5f,  0.5f}, // 4
            { 0.5f, -0.5f,  0.5f}, // 5
            { 0.5f,  0.5f,  0.5f}, // 6
            {-0.5f,  0.5f,  0.5f}  // 7
        };

        const glm::vec3 normals[] = {
            { 0.0f,  0.0f, -1.0f}, // Front
            { 0.0f,  0.0f,  1.0f}, // Back
            {-1.0f,  0.0f,  0.0f}, // Left
            { 1.0f,  0.0f,  0.0f}, // Right
            { 0.0f, -1.0f,  0.0f}, // Bottom
            { 0.0f,  1.0f,  0.0f}  // Top
        };

        const glm::vec3 colors[] = {
            {1.0f, 0.0f, 0.0f}, // Red
            {0.0f, 1.0f, 0.0f}, // Green
            {0.0f, 0.0f, 1.0f}, // Blue
            {1.0f, 1.0f, 0.0f}, // Yellow
            {1.0f, 0.0f, 1.0f}, // Magenta
            {0.0f, 1.0f, 1.0f}  // Cyan
        };

        const unsigned int indices[] = {
            0, 1, 2,  2, 3, 0,  // Front
            4, 5, 6,  6, 7, 4,  // Back
            0, 3, 7,  7, 4, 0,  // Left
            1, 5, 6,  6, 2, 1,  // Right
            0, 1, 5,  5, 4, 0,  // Bottom
            3, 2, 6,  6, 7, 3   // Top
        };

        for (int i = 0; i < 36; i++)
        {
            const unsigned int index = indices[i];
            const int face = i / 6;

            Vertex vertex;
            vertex.position = positions[index];
            vertex.normal   = normals[face];
            vertex.color    = colors[face];
            cubeVertices.push_back(vertex);
        }

        return cubeVertices;
    }

    std::vector<Vertex> createPyramidVertices()
    {
        std::vector<Vertex> pyramidVertices;
        pyramidVertices.reserve(18);

        // 5 вершин: 4 кути основи (y = -0.5) та вершина піраміди
        const glm::vec3 positions[] = {
            {-0.5f, -0.5f, -0.5f}, // 0
            { 0.5f, -0.5f, -0.5f}, // 1
            { 0.5f, -0.5f,  0.5f}, // 2
            {-0.5f, -0.5f,  0.5f}, // 3
            { 0.0f,  0.5f,  0.0f}  // 4 - вершина
        };

        // 6 трикутників: 4 бічні грані + 2 трикутники основи
        const unsigned int indices[] = {
            0, 1, 4,  // Бічна грань (z = -0.5)
            1, 2, 4,  // Бічна грань (x = +0.5)
            2, 3, 4,  // Бічна грань (z = +0.5)
            3, 0, 4,  // Бічна грань (x = -0.5)
            0, 2, 1,  // Основа (трикутник 1)
            0, 3, 2   // Основа (трикутник 2)
        };

        // Кольори: по одному на кожну з 5 граней (основа - один колір)
        const glm::vec3 colors[] = {
            {1.0f, 0.0f, 0.0f}, // Red
            {0.0f, 1.0f, 0.0f}, // Green
            {0.0f, 0.0f, 1.0f}, // Blue
            {1.0f, 1.0f, 0.0f}, // Yellow
            {1.0f, 0.0f, 1.0f}  // Magenta (основа)
        };

        const glm::vec3 center(0.0f, 0.0f, 0.0f); // центр піраміди (для перевірки напрямку нормалі)

        for (int tri = 0; tri < 6; tri++)
        {
            const glm::vec3& a = positions[indices[tri * 3 + 0]];
            const glm::vec3& b = positions[indices[tri * 3 + 1]];
            const glm::vec3& c = positions[indices[tri * 3 + 2]];

            // Нормаль грані через векторний добуток
            glm::vec3 normal = glm::normalize(glm::cross(b - a, c - a));

            // Нормаль має дивитися назовні від центру піраміди
            const glm::vec3 faceCenter = (a + b + c) / 3.0f;
            if (glm::dot(normal, faceCenter - center) < 0.0f)
                normal = -normal;

            const int colorIndex = tri < 4 ? tri : 4;

            for (int k = 0; k < 3; k++)
            {
                Vertex vertex;
                vertex.position = positions[indices[tri * 3 + k]];
                vertex.normal   = normal;
                vertex.color    = colors[colorIndex];
                pyramidVertices.push_back(vertex);
            }
        }

        return pyramidVertices;
    }
}
