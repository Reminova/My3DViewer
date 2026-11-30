cmake_minimum_required(VERSION 3.10)

project(My3DViewer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Пошук бібліотек
find_package(OpenGL REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

# Виконуваний файл
add_executable(My3DViewer
    main.cpp
    ViewerWindow.h
    ViewerWindow.cpp
    OpenglRenderSystem.h
    OpenglRenderSystem.cpp
    Vertex.h
    GeometryPrimitives.h
    GeometryPrimitives.cpp
)

# glm - header-only, лінкувати не потрібно (але шляхи підключаємо)
target_link_libraries(My3DViewer PRIVATE glfw OpenGL::GL glm::glm)
