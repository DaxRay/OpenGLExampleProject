#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>
#include "ShaderPrograms.h"
#include "PointReader.h"
#include <GLFW/glfw3.h>

class Renderer {
 public:
  Renderer(GLFWwindow* window, std::vector<Point>& points) : window(window) {
    programs.Compile();
    for (int i = 0; i < 3; ++i) {
      model_location[i] = glGetUniformLocation(programs[i], "model");
    }


    float light_positions[2][3] = {
      // {0.0f, 2.0f, 0.0f},
      // {0.0f, -1.0f, -1.0f},
      // {1.0f, 0.0f, -1.0f},
      // {-1.0f, 0.0f, -1.0f}
      {0.0, 2.0, -2.0},
      {0.0, -1.0, -2.0},
    };
    for (int i = 0; i < 4; ++i) {
      glUseProgram(programs[i]);
      int light_location = glGetUniformLocation(programs[i], "light_positions[0]");
      glUniform3fv(light_location, 2, &light_positions[0][0]);
      view_location[i] = glGetUniformLocation(programs[i], "view");
      projection_location[i] = glGetUniformLocation(programs[i], "projection");
      glUniform1f(glGetUniformLocation(programs[i], "depth_scale"),
                  1.0f / (far_plane - near_plane));
      radius_location[i] = glGetUniformLocation(programs[i], "point_radius");
    }

    point_count = static_cast<int>(points.size());
    for (int i = 0; i < 2; ++i) {
      Point point{};
      for (int j = 0; j < 3; ++j) {
        point.position[j] = light_positions[i][j];
      }
      points.push_back(point);
    }

    // буффера
    {
      glBindVertexArray(programs.parray());
      glBindBuffer(GL_ARRAY_BUFFER, programs.pbuf());

      glBufferData(GL_ARRAY_BUFFER, points.size() * sizeof(Point), points.data(),
                   GL_STATIC_DRAW);
      glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Point),
                            reinterpret_cast<void*>(offsetof(Point, position)));
      glEnableVertexAttribArray(0);

      // Нормаль.
      glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Point),
                            reinterpret_cast<void*>(offsetof(Point, normal)));
      glEnableVertexAttribArray(1);

    }
    glEnable(GL_DEPTH_TEST);


    previous_time = glfwGetTime();
    angleY = 0;
    angleX = 0;
  }

  Renderer(const Renderer&) = delete;
  Renderer& operator=(const Renderer&) = delete;

  void ProcessInput() {
    glfwPollEvents();
    double now = glfwGetTime();
    float delta = static_cast<float>(now - previous_time);
    previous_time = now;

    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
      angleY -= delta;
    }
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
      angleY += delta;
    }
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
      angleX -= delta;
    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
      angleX += delta;
    }
    if (glfwGetKey(window, GLFW_KEY_EQUAL) == GLFW_PRESS ||
        glfwGetKey(window, GLFW_KEY_KP_ADD) == GLFW_PRESS) {
      view_size /= 1.0f + delta;
    }
    if (glfwGetKey(window, GLFW_KEY_MINUS) == GLFW_PRESS ||
        glfwGetKey(window, GLFW_KEY_KP_SUBTRACT) == GLFW_PRESS) {
      view_size *= 1.0f + delta;
    }
    view_size = std::clamp(view_size, 0.1f, 20.0f);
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

  bool BeginFrame() {
    glfwGetFramebufferSize(window, &width, &height);
    if (width <= 0 || height <= 0) {
      return false;
    }
    glViewport(0, 0, width, height);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    return true;
  }

  void UpdateMatrices() {
    float cx = std::cos(angleX);
    float sx = std::sin(angleX);
    float cy = std::cos(angleY);
    float sy = std::sin(angleY);
    float model[16] = {
        cy, 0, -sy, 0,
        sy * sx, cx, cy * sx, 0,
        sy * cx, -sx, cy * cx, 0,
        0, 0, 0, 1};
    float view[16] = {
        1, 0, 0, 0,
        0, 1, 0, 0,
        0, 0, 1, 0,
        -camera_position[0], -camera_position[1], -camera_position[2], 1};
    float aspect = static_cast<float>(width) / height;
    float depth = far_plane - near_plane;
    float projection[16] = {
        1.0f / (view_size * aspect), 0, 0, 0,
        0, 1.0f / view_size, 0, 0,
        0, 0, 2.0f / depth, 0,
        0, 0, -(far_plane + near_plane) / depth, 1};

    glUseProgram(programs[mode_draw - 1]);
    glUniformMatrix4fv(model_location[mode_draw - 1], 1, GL_FALSE, model);
    glUniformMatrix4fv(view_location[mode_draw - 1], 1, GL_FALSE, view);
    glUniformMatrix4fv(projection_location[mode_draw - 1], 1, GL_FALSE,
                       projection);
    glUseProgram(programs[3]);
    glUniformMatrix4fv(view_location[3], 1, GL_FALSE, view);
    glUniformMatrix4fv(projection_location[3], 1, GL_FALSE, projection);
  }

  void DrawPoints() {
    glUseProgram(programs[mode_draw - 1]);
    if (mode_draw == 2 || mode_draw == 3) {
      glUniform1f(radius_location[mode_draw - 1], point_size * view_size / height);
    }
    glBindVertexArray(programs.parray());
    glPointSize(point_size);
    glDrawArrays(GL_POINTS, 0, point_count);
  }

  void DrawLights() {
    glUseProgram(programs[3]);
    glBindVertexArray(programs.parray());
    glPointSize(12.0f);
    glDisable(GL_DEPTH_TEST);
    glDrawArrays(GL_POINTS, point_count, 2);
    glEnable(GL_DEPTH_TEST);
  }

  void EndFrame() {
    glfwSwapBuffers(window);
  }

 private:
  GLFWwindow* window;
  ShaderPrograms programs;
  int point_count = 0;
  int width = 0;
  int height = 0;
  double previous_time = 0;
  float angleY = 0;
  float angleX = 0;
  int model_location[3];
  int view_location[4];
  int projection_location[4];

  float camera_position[3] = {0.0f, 0.0f, -3.0f};
  float view_size = 2.0f;
  float near_plane = 0.1f;
  float far_plane = 10.0f;
  int radius_location[4];
  int mode_draw = 1;
  float point_size = 5.0f;

};
