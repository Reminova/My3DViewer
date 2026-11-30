#include "OpenglRenderSystem.h"

#include <GLFW/glfw3.h> // підключає заголовок OpenGL
#include <glm/gtc/type_ptr.hpp>

namespace
{
    // Константа OpenGL для світла з індексом 0..7 (GL_LIGHT0 ... GL_LIGHT7)
    GLenum GetLight(uint32_t index)
    {
        switch (index)
        {
        case 0: return GL_LIGHT0;
        case 1: return GL_LIGHT1;
        case 2: return GL_LIGHT2;
        case 3: return GL_LIGHT3;
        case 4: return GL_LIGHT4;
        case 5: return GL_LIGHT5;
        case 6: return GL_LIGHT6;
        case 7: return GL_LIGHT7;
        default: return GL_LIGHT0;
        }
    }
}

void OpenglRenderSystem::init()
{
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_NORMALIZE);

    // Щоб при увімкненому освітленні враховувався колір вершин (glColor3f)
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
}

void OpenglRenderSystem::clearDisplay(float r, float g, float b)
{
    glClearColor(r, g, b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void OpenglRenderSystem::setViewport(double x, double y, double width, double height)
{
    glViewport(static_cast<GLint>(x), static_cast<GLint>(y),
               static_cast<GLsizei>(width), static_cast<GLsizei>(height));
}

void OpenglRenderSystem::renderTriangleSoup(const std::vector<Vertex>& vertices)
{
    renderData(vertices, GL_TRIANGLES);
}

void OpenglRenderSystem::renderLines(const std::vector<Vertex>& vertices)
{
    renderData(vertices, GL_LINES);
}

void OpenglRenderSystem::renderData(const std::vector<Vertex>& vertices, unsigned int mode)
{
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(m_projection));

    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(glm::value_ptr(m_view * m_world));

    glBegin(mode);
    for (const Vertex& v : vertices)
    {
        glNormal3f(v.normal.x, v.normal.y, v.normal.z);
        glColor3f(v.color.r, v.color.g, v.color.b);
        glVertex3f(v.position.x, v.position.y, v.position.z);
    }
    glEnd();
}

void OpenglRenderSystem::setupLight(uint32_t index, glm::vec3 position, glm::vec3 Ia, glm::vec3 Id, glm::vec3 Is)
{
    const GLenum light = GetLight(index);

    const GLfloat ambient[]  = { Ia.r, Ia.g, Ia.b, 1.0f };
    const GLfloat diffuse[]  = { Id.r, Id.g, Id.b, 1.0f };
    const GLfloat specular[] = { Is.r, Is.g, Is.b, 1.0f };
    const GLfloat pos[]      = { position.x, position.y, position.z, 1.0f };

    glLightfv(light, GL_AMBIENT, ambient);
    glLightfv(light, GL_DIFFUSE, diffuse);
    glLightfv(light, GL_SPECULAR, specular);

    // Позиція світла перетворюється поточною MODELVIEW матрицею,
    // тому тимчасово ставимо одиничну (світло задане в координатах камери).
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glLightfv(light, GL_POSITION, pos);
    glPopMatrix();

    if (!glIsEnabled(GL_LIGHTING))
        glEnable(GL_LIGHTING);
}

void OpenglRenderSystem::turnLight(uint32_t index, bool enable)
{
    if (enable)
        glEnable(GetLight(index));
    else
        glDisable(GetLight(index));
}
