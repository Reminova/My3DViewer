#include <iostream>
#include <stdexcept>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <GLFW/glfw3.h>

#include "ViewerWindow.h"
#include "OpenglRenderSystem.h"
#include "GeometryPrimitives.h"

// Яку фігуру зараз показуємо
enum class Shape { Cube, Pyramid };
static Shape g_shape = Shape::Cube;

void renderScene(OpenglRenderSystem& rs)
{
    static const auto& cube    = GeometryPrimitives::createCubeVertices();
    static const auto& pyramid = GeometryPrimitives::createPyramidVertices();

    if (g_shape == Shape::Cube)
        rs.renderTriangleSoup(cube);
    else
        rs.renderTriangleSoup(pyramid);
}

void moveCube(OpenglRenderSystem& rs, glm::vec3 offset)
{
    rs.setViewMatrix(glm::translate(rs.getViewMatrix(), offset));
}

int main()
{
    constexpr int width  = 640;
    constexpr int height = 480;

    try
    {
        ViewerWindow window("myWindow", width, height);
        OpenglRenderSystem rs;

        // Керування:
        //  стрілки - зсув фігури, Space - перемкнути куб/піраміда, Esc - вихід
        window.setKeyCallback([&rs, &window](KeyCode key, Action action, Modifier /*mods*/)
        {
            if (action == Action::Release)
                return;

            constexpr float step = 0.1f;
            // Камера стоїть на z = -3 і дивиться в +Z, тому екранний "вправо" = світова -X
            switch (key)
            {
            case KeyCode::Up:    moveCube(rs, { 0.0f,  step, 0.0f}); break;
            case KeyCode::Down:  moveCube(rs, { 0.0f, -step, 0.0f}); break;
            case KeyCode::Left:  moveCube(rs, { step, 0.0f, 0.0f});  break;
            case KeyCode::Right: moveCube(rs, {-step, 0.0f, 0.0f});  break;
            case KeyCode::Space:
                g_shape = (g_shape == Shape::Cube) ? Shape::Pyramid : Shape::Cube;
                break;
            case KeyCode::Escape:
                glfwSetWindowShouldClose(window.getGLFWHandle(), GLFW_TRUE);
                break;
            default: break;
            }
        });

        rs.init();

        // Біле світло зверху (параметри можна змінити за завданням)
        rs.setupLight(0, glm::vec3(0.0f, 5.0f, 0.0f),
                         glm::vec3(0.3f, 0.3f, 0.3f),
                         glm::vec3(1.0f, 1.0f, 1.0f),
                         glm::vec3(1.0f, 1.0f, 1.0f));
        rs.turnLight(0, true);

        // Камера
        glm::vec3 cameraPosition(0.0f, 0.0f, -3.0f);
        glm::vec3 lookAtCenter(0.0f, 0.0f, 0.0f);
        glm::vec3 cameraUpVector(0.0f, 1.0f, 0.0f);
        rs.setViewMatrix(glm::lookAt(cameraPosition, lookAtCenter, cameraUpVector));
        rs.setProjectionMatrix(glm::perspective(glm::radians(60.0f), float(width) / float(height), 0.1f, 500.f));

        // Невеликий поворот фігури, щоб було видно, що вона 3D
        glm::mat4 world = glm::rotate(glm::mat4(1.0f), glm::radians(30.0f), glm::vec3(1.0f, 0.0f, 0.0f));
        world = glm::rotate(world, glm::radians(30.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        rs.setWorldMatrix(world);

        while (!glfwWindowShouldClose(window.getGLFWHandle()))
        {
            const int w = window.getWidth();
            const int h = window.getHeight();

            rs.setViewport(0, 0, w, h);
            if (h > 0)
                rs.setProjectionMatrix(glm::perspective(glm::radians(60.0f), float(w) / float(h), 0.1f, 500.f));

            rs.clearDisplay(0.5f, 0.5f, 0.5f);
            renderScene(rs);

            glfwSwapBuffers(window.getGLFWHandle());
            glfwWaitEvents();
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Помилка: " << e.what() << "\n";
        return -1;
    }

    return 0;
}
