#ifdef _WIN32
#include <windows.h>
#endif

#include <algorithm>
#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>
#include <GLFW/glfw3.h>
#include <glad/gl.h>
#include "Renderer.h"
#include "Window.h"
#include "PointReader.h"

int main() try {
  float minposition[3];
  float maxposition[3];
  std::vector<Point> points;
#ifdef _WIN32
  SetConsoleCP(CP_UTF8);
#endif

#ifdef USE_DEFAULT_POINT_FILE
  std::string path = "detail.xyzn";
#else
  std::string path;
  std::cout << "Enter file path: ";
  std::getline(std::cin, path);
#endif

  PointReader reader(path);
  reader.ReadPoints(points);

  // обработка точек
  {
    if (points.empty()) {
      return 0;
    }

    bool firstiter = true;
    for (const Point& point : points) {
      for (short i = 0; i < 3; ++i) {
        if (firstiter) {
          maxposition[i] = point.position[i];
          minposition[i] = point.position[i];
        } else {
          maxposition[i] = std::max(point.position[i], maxposition[i]);
          minposition[i] = std::min(point.position[i], minposition[i]);
        }
      }
      if (firstiter) firstiter = false;
    }

    float center[3];
    float sizeposition = 0;
    for (short i = 0; i < 3; ++i) {
      center[i] = (minposition[i] + maxposition[i]) / 2.0;
      sizeposition = std::max(maxposition[i] - minposition[i], sizeposition);
    }

    for (Point& point : points) {
      for (short i = 0; i < 3; ++i) {
        point.position[i] -= center[i];
        if (sizeposition > 0) {
          point.position[i] *= 2.0 / sizeposition;
        }
      }
      // point.position[2] -= 1.0f;
    }
  }
  std::cout << " Keys 1 or 2 or 3 in real time and change mode draw. Points: " << points.size() << '\n';

  Window app_window(1000, 800, "Point cloud");
  GLFWwindow* window = app_window.get();
  if (!window) {
    throw std::runtime_error("Cannot initialize window");
  }

  Renderer renderer(window, points);
  while (!glfwWindowShouldClose(window)) {
    renderer.ProcessInput();
    if (!renderer.BeginFrame()) {
      continue;
    }
    renderer.UpdateMatrices();
    renderer.DrawPoints();
    renderer.DrawLights();
    renderer.EndFrame();
  }
  return 0;
} catch (const std::exception& error) {
  std::cerr << error.what() << '\n';
  return 1;
} catch (...) {
  std::cerr << "Unknown error\n";
  return 1;
}
