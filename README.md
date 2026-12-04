# OpenGLExampleProject

C++17, OpenGL 3.3, GLFW 3.4, GLAD. CMake 3.20 или новее.
GLFW и GLAD включены в external; скачивать их отдельно не нужно.

## Linux (Ubuntu / Debian)

Установите инструменты сборки и заголовки X11:

```sh
sudo apt update
sudo apt install -y git build-essential cmake xorg-dev
```

Клонирование, сборка и запуск с тестовым облаком:

```sh
git clone https://github.com/DaxRay/OpenGLExampleProject.git
cd OpenGLExampleProject
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DUSE_DEFAULT_POINT_FILE=ON
cmake --build build --parallel
cmake --build build --target run
```

Для Fedora зависимости устанавливаются так:

```sh
sudo dnf install git gcc gcc-c++ cmake make libX11-devel libXext-devel libXcursor-devel libXi-devel libXinerama-devel libXrandr-devel
```

По умолчанию Linux-сборка использует X11. В сеансе Wayland нужен XWayland.
Для запуска нужна графическая сессия и драйвер с поддержкой OpenGL 3.3.
Данные из data/detail.zip автоматически распаковываются и копируются рядом
с программой. Цель run запускает программу из этой папки.
При ручном запуске:

```sh
cd build/NanofortProject
./NanofortProject
```

## Выбор файла

USE_DEFAULT_POINT_FILE=ON открывает detail.xyzn без запроса.
OFF (значение по умолчанию) запрашивает путь в консоли:

```sh
cmake -S . -B build -DUSE_DEFAULT_POINT_FILE=OFF
cmake --build build --target run
```

На Linux относительный путь отсчитывается от рабочей папки запуска,
на Windows — от папки исполняемого файла. Можно вводить абсолютный путь.
Путь к шейдерам задаётся CMake для текущей копии исходников;
не удаляйте папку исходников после сборки.

## Windows

Откройте папку проекта в Visual Studio с компонентом
«Разработка классических приложений на C++» и поддержкой CMake.
Или выполните:

```sh
cmake -S . -B build -DUSE_DEFAULT_POINT_FILE=ON
cmake --build build --config Release
cmake --build build --config Release --target run
```

## Управление

Стрелки вращают модель, плюс и минус меняют масштаб, клавиши 1, 2, 3
переключают режим отрисовки.
