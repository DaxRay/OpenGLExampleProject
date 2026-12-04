#include <windows.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>
#include <GLFW/glfw3.h>
#include <glad/gl.h>
#include "ShaderPrograms.h"

struct Point {
  float position[3];
  float normal[3];
};

bool ReadPoints(const std::string& path, std::vector<Point>& points) {
  wchar_t executable_path[MAX_PATH]{};
  GetModuleFileNameW(nullptr, executable_path, MAX_PATH);
  std::ifstream file(std::filesystem::path(executable_path).parent_path() / path,
                     std::ios::binary);
  if (!file) {
    std::cout << "Cannot open file\n";
    return false;
  }

  auto read_start = std::chrono::steady_clock::now();
  constexpr size_t kBlockSize = 64 * 1024;
  char buffer[kBlockSize];
  std::string data;
  while (file.read(buffer, kBlockSize) || file.gcount() > 0) {
    data.append(buffer, static_cast<size_t>(file.gcount()));
  }
  if (file.bad()) {
    std::cout << "Cannot read file\n";
    return false;
  }
  file.close();

  size_t line_count = std::count(data.begin(), data.end(), '\n');
  if (!data.empty() && data.back() != '\n') {
    ++line_count;
  }


  points.reserve(line_count);
  std::istringstream input(data);
  std::string().swap(data);
  Point point{};
  while (input >> point.position[0] >> point.position[1] >>
         point.position[2] >> point.normal[0] >> point.normal[1] >>
         point.normal[2]) {
    input.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    points.push_back(point);
  }
  auto read_end = std::chrono::steady_clock::now();
  double read_seconds =
      std::chrono::duration<double>(read_end - read_start).count();
  std::cout << "Read points: " << read_seconds << " s\n";
  return true;
}

int main() {
  GLFWwindow* window;
  float minposition[3];
  float maxposition[3];
  std::vector<Point> points;
  float previous_time;
  float angleY;
  float angleX;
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

  SetConsoleCP(CP_UTF8);

#ifdef USE_DEFAULT_POINT_FILE
  std::string path = "detail.xyzn";
#else
  std::string path;
  std::cout << "Enter file path: ";
  std::getline(std::cin, path);
#endif

  if (!ReadPoints(path, points)) {
    return 1;
  }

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

  // создание окан и подготвока
  {
    if (!glfwInit()) {
      std::cout << "Cannot initialize GLFW\n";
      return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window =
        glfwCreateWindow(1000, 800, "Point cloud", nullptr, nullptr);

    if (!window) {
      std::cout << "Cannot create window\n";
      glfwTerminate();
      return 1;
    }
    glfwMakeContextCurrent(window);

    gladLoadGL(glfwGetProcAddress);
  }

  int result = 0;
  {
    ShaderPrograms programs(window);
    if (programs.Compile()) {
    } else {
      return 1;
    }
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

    int point_count = static_cast<int>(points.size());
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


    while (!glfwWindowShouldClose(window)) {
      // обработка конопок
      {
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

      //

      int width, height;
      glfwGetFramebufferSize(window, &width, &height);
      if (width <= 0 || height <= 0) {
        continue;
      }
      glViewport(0, 0, width, height);

      glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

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
      if (mode_draw == 2 || mode_draw == 3) {
        glUniform1f(radius_location[mode_draw - 1], point_size * view_size / height);
      }
      glBindVertexArray(programs.parray());
      glPointSize(point_size);
      glDrawArrays(GL_POINTS, 0, point_count);
      glUseProgram(programs[3]);
      glUniformMatrix4fv(view_location[3], 1, GL_FALSE, view);
      glUniformMatrix4fv(projection_location[3], 1, GL_FALSE, projection);
      glPointSize(12.0f);
      glDisable(GL_DEPTH_TEST);
      glDrawArrays(GL_POINTS, point_count, 2);
      glEnable(GL_DEPTH_TEST);
      // glDrawArrays(GL_POINTS, 0, 1000);
      glfwSwapBuffers(window);

    }
  }
  return 0;
}
