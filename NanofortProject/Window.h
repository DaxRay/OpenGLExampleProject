#pragma once
#include <GLFW/glfw3.h>

class Window {
 public:
  Window(int width, int height, const char* title);

  Window(const Window&) = delete;
  Window& operator=(const Window&) = delete;

  ~Window();

  GLFWwindow* get() const;

 private:
  GLFWwindow* window_ = nullptr;
  bool initialized_ = false;
};
