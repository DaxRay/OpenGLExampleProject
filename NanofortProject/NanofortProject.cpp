#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>
#include <GLFW/glfw3.h>
#include <glad/gl.h>
#include "Renderer.h"
#include "Window.h"
#include "PointReader.h"
#include "Point.h"

int main() try {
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

  if (points.empty()) {
    return 0;
  }
  NormalizePoints(points);

  std::cout << " Keys 1 or 2 or 3 in real time and change mode draw. +/-: zoom. Points: " << points.size() << '\n';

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
