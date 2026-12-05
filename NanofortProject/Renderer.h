#pragma once
#include <array>
#include <vector>
#include "Camera.h"
#include "ShaderProgram.h"
#include "Point.h"
#include <GLFW/glfw3.h>

class Renderer {
 public:
  Renderer(GLFWwindow* window, std::vector<Point>& points);

  Renderer(const Renderer&) = delete;
  Renderer& operator=(const Renderer&) = delete;

  Renderer(Renderer&&) = delete;
  Renderer& operator=(Renderer&&) = delete;

  ~Renderer();

  void ProcessInput();

  bool BeginFrame();

  void UpdateMatrices();

  void DrawPoints();

  void DrawLights();

  void EndFrame();

 private:
  static constexpr int kModeCount = 3;
  struct DrawMode {
    ShaderProgram program;
    int model_location = -1;
    int view_location = -1;
    int projection_location = -1;
    int radius_location = -1;
    bool uses_point_radius = false;
  };
  struct ShaderFiles {
    const char* vertex;
    const char* fragment;
    bool uses_point_radius;
  };
  static constexpr int kLightCount = 2;
  Camera camera;
  GLFWwindow* window;
  std::array<DrawMode, kModeCount> modes;
  ShaderProgram light_program;
  int light_view_location = -1;
  int light_projection_location = -1;
  unsigned int parray_ = 0;
  unsigned int pbuf_ = 0;
  int point_count = 0;
  int width = 0;
  int height = 0;
  double previous_time = 0;

  int mode_draw = 1;
  float point_size = 10.0f;

};
