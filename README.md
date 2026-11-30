\# My3DViewer



Цей проект реалізує 3D-вьювер, який може завантажувати та відображати файли STL.



\## Використані технології

\- C++17

\- CMake

\- vcpkg (менеджер залежностей)

\- GLM, GLFW



\## Встановлення залежностей та збірка (Windows)



1\. Клонування `vcpkg` та ініціалізація:

```cmd

git clone \[https://github.com/microsoft/vcpkg.git](https://github.com/microsoft/vcpkg.git)

cd vcpkg

bootstrap-vcpkg.bat


vcpkg.exe integrate install


```
Vector: (1, 0, 0)
GLFW успішно ініціалізовано
```
Лабораторна робота 7 виконана.
> Примітка: на сервері без дисплея `glfwInit()` може завершитись помилкою — це нормально, запускайте на машині з графічним середовищем.

