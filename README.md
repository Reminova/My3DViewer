# My3DViewer

Цей проект реалізує 3D-вьювер, який може завантажувати та відображати файли STL.

## Використані технології

- C++17
- CMake
- vcpkg (менеджер залежностей)
- GLM, GLFW, Glad

## Збірка

### 1. Встановлення vcpkg (Linux)

```bash
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
./bootstrap-vcpkg.sh
./vcpkg integrate install
```

### 2. Встановлення залежностей

```bash
./vcpkg install glm glfw3
```

### 3. Збірка проекту

```bash
cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=<шлях до vcpkg>/scripts/buildsystems/vcpkg.cmake
cmake --build build
./build/My3DViewer
```

Очікуваний вивід:

```
Vector: (1, 0, 0)
GLFW успішно ініціалізовано
```
Лабораторна робота 7 виконана.
> Примітка: на сервері без дисплея `glfwInit()` може завершитись помилкою — це нормально, запускайте на машині з графічним середовищем.
