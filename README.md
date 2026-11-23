# OpenGLExampleProject

C++17, OpenGL 3.3, GLFW 3.4, GLAD.

Откройте папку проекта в Visual Studio с установленным компонентом «Разработка классических приложений на C++». Выберите цель NanofortProject.exe и запустите сборку.

Библиотеки включены в external. Данные включены в data/detail.zip и автоматически распаковываются CMake. Пути к данным и шейдерам задаются при сборке.

```sh
cmake -S . -B build
cmake --build build --config Release
```

Стрелки влево и вправо поворачивают модель вокруг оси Y.
