#pragma once
#include <iostream>
#include <glad/gl.h>
#include <GLFW/glfw3.h>

class Window {
 public:
  Window(int width, int height, const char* title) {
    initialized_ = glfwInit() != 0;
    if (!initialized_) {
      std::cout << "Cannot initialize GLFW\n";
      return;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    window_ = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!window_) {
      std::cout << "Cannot create window\n";
      return;
    }
    glfwMakeContextCurrent(window_);
    if (!gladLoadGL(glfwGetProcAddress)) {
      std::cout << "Cannot initialize OpenGL\n";
      glfwDestroyWindow(window_);
      window_ = nullptr;
    }
  }

  Window(const Window&) = delete;
  Window& operator=(const Window&) = delete;

  ~Window() {
    if (window_) {
      glfwDestroyWindow(window_);
    }
    if (initialized_) {
      glfwTerminate();
    }
  }

  GLFWwindow* get() const { return window_; }

 private:
  GLFWwindow* window_ = nullptr;
  bool initialized_ = false;
};
