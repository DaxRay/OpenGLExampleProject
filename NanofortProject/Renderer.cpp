#include <glad/gl.h>
#include "Renderer.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <vector>
#include "ShaderProgram.h"
#include "Point.h"
#include "Camera.h"
#include <GLFW/glfw3.h>


Renderer::Renderer(GLFWwindow* window, std::vector<Point>& points) : window(window) {
  const std::array<ShaderFiles, kModeCount> files = {{
      {SHADER_DIR "/point1.vert", SHADER_DIR "/point1.frag", false},
      {SHADER_DIR "/point2.vert", SHADER_DIR "/point2.frag", true},
      {SHADER_DIR "/point3.vert", SHADER_DIR "/point3.frag", true}}};
  for (int i = 0; i < kModeCount; ++i) {
    DrawMode& mode = modes[i];
    mode.program.Compile(files[i].vertex, files[i].fragment);
    mode.uses_point_radius = files[i].uses_point_radius;
    mode.model_location = glGetUniformLocation(mode.program.id(), "model");
    mode.view_location = glGetUniformLocation(mode.program.id(), "view");
    mode.projection_location = glGetUniformLocation(mode.program.id(), "projection");
    mode.radius_location = glGetUniformLocation(mode.program.id(), "point_radius");
  }
  light_program.Compile(SHADER_DIR "/light.vert", SHADER_DIR "/light.frag");
  light_view_location = glGetUniformLocation(light_program.id(), "view");
  light_projection_location = glGetUniformLocation(light_program.id(), "projection");

  std::array<std::array<float, Point::kDimension>, kLightCount> light_positions = {{
    // {0.0f, 2.0f, 0.0f},
    // {0.0f, -1.0f, -1.0f},
    // {1.0f, 0.0f, -1.0f},
    // {-1.0f, 0.0f, -1.0f}
    {0.0, 2.0, -2.0},
    {0.0, -1.0, -2.0},
  }};
  for (DrawMode& mode : modes) {
    mode.program.Use();
    int light_location = glGetUniformLocation(mode.program.id(), "light_positions[0]");
    glUniform3fv(light_location, kLightCount, &light_positions[0][0]);
    glUniform1f(glGetUniformLocation(mode.program.id(), "depth_scale"),
                camera.depth_scale());
  }

  point_count = static_cast<int>(points.size());
  for (int i = 0; i < kLightCount; ++i) {
    Point point{};
    for (int j = 0; j < Point::kDimension; ++j) {
      point.position[j] = light_positions[i][j];
    }
    points.push_back(point);
  }

  glGenVertexArrays(1, &parray_);
  glGenBuffers(1, &pbuf_);

  // буффера
  {
    glBindVertexArray(parray_);
    glBindBuffer(GL_ARRAY_BUFFER, pbuf_);

    glBufferData(GL_ARRAY_BUFFER, points.size() * sizeof(Point), points.data(),
                 GL_STATIC_DRAW);
    glVertexAttribPointer(0, Point::kDimension, GL_FLOAT, GL_FALSE, sizeof(Point),
                          reinterpret_cast<void*>(offsetof(Point, position)));
    glEnableVertexAttribArray(0);

    // Нормаль.
    glVertexAttribPointer(1, Point::kDimension, GL_FLOAT, GL_FALSE, sizeof(Point),
                          reinterpret_cast<void*>(offsetof(Point, normal)));
    glEnableVertexAttribArray(1);

  }
  glEnable(GL_DEPTH_TEST);


  previous_time = glfwGetTime();
}

Renderer::~Renderer() {
  glDeleteVertexArrays(1, &parray_);
  glDeleteBuffers(1, &pbuf_);
}

void Renderer::ProcessInput() {
  glfwPollEvents();
  double now = glfwGetTime();
  float delta = static_cast<float>(now - previous_time);
  previous_time = now;

  if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
    camera.Rotate(0, -delta);
  }
  if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
    camera.Rotate(0, delta);
  }
  if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
    camera.Rotate(-delta, 0);
  }
  if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
    camera.Rotate(delta, 0);
  }
  if (glfwGetKey(window, GLFW_KEY_EQUAL) == GLFW_PRESS ||
      glfwGetKey(window, GLFW_KEY_KP_ADD) == GLFW_PRESS) {
    camera.Zoom(1.0f / (1.0f + delta));
  }
  if (glfwGetKey(window, GLFW_KEY_MINUS) == GLFW_PRESS ||
      glfwGetKey(window, GLFW_KEY_KP_SUBTRACT) == GLFW_PRESS) {
    camera.Zoom(1.0f + delta);
  }
  if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) {
    mode_draw = 1;
  }
  if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) {
    mode_draw = 2;
  }
  if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) {
    mode_draw = 3;
  }
}

bool Renderer::BeginFrame() {
  glfwGetFramebufferSize(window, &width, &height);
  if (width <= 0 || height <= 0) {
    return false;
  }
  glViewport(0, 0, width, height);

  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  return true;
}

void Renderer::UpdateMatrices() {
  const auto model = camera.Model();
  const auto view = camera.View();
  const auto projection = camera.Projection(static_cast<float>(width) / height);

  DrawMode& mode = modes[mode_draw - 1];
  mode.program.Use();
  glUniformMatrix4fv(mode.model_location, 1, GL_FALSE, model.data());
  glUniformMatrix4fv(mode.view_location, 1, GL_FALSE, view.data());
  glUniformMatrix4fv(mode.projection_location, 1, GL_FALSE,
                     projection.data());
  light_program.Use();
  glUniformMatrix4fv(light_view_location, 1, GL_FALSE, view.data());
  glUniformMatrix4fv(light_projection_location, 1, GL_FALSE, projection.data());
}

void Renderer::DrawPoints() {
  DrawMode& mode = modes[mode_draw - 1];
  mode.program.Use();
  if (mode.uses_point_radius) {
    glUniform1f(mode.radius_location, point_size * camera.view_size() / height);
  }
  glBindVertexArray(parray_);
  glPointSize(point_size);
  glDrawArrays(GL_POINTS, 0, point_count);
}

void Renderer::DrawLights() {
  light_program.Use();
  glBindVertexArray(parray_);
  glPointSize(12.0f);
  glDisable(GL_DEPTH_TEST);
  glDrawArrays(GL_POINTS, point_count, kLightCount);
  glEnable(GL_DEPTH_TEST);
}

void Renderer::EndFrame() {
  glfwSwapBuffers(window);
}
