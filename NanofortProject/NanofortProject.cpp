#include <windows.h>

#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include <GLFW/glfw3.h>
#include <glad/gl.h>
#include <sstream>

std::string ReadShader(const std::string& path) {
  std::ifstream input(path);
  if (!input) {
    std::cout << "Cannot open shader: " << path << '\n';
    return {};
  }

  std::ostringstream source;
  source << input.rdbuf();
  return source.str();
}

struct Point {
  float position[3];
  float normal[3];
};

int main() {
  unsigned int program;
  GLFWwindow* window;
  float minposition[3];
  float maxposition[3];
  std::vector<Point> points;
  unsigned int pbuf, parray;
  float previous_time;
  float angleY;
  float angleX;
  int angleY_location;
  int angleX_location;

  int mode_draw = 1;

  SetConsoleCP(CP_UTF8);

  std::string path = POINT_DATA_FILE;

  std::ifstream input(std::filesystem::u8path(path));
  if (!input) {
    std::cout << "Cannot open file\n";
    return 1;
  }

  // обработка точек
  {
    Point point{};
    bool firstiter = true;
    while (input >> point.position[0] >> point.position[1] >>
           point.position[2] >> point.normal[0] >> point.normal[1] >>
           point.normal[2]) {
      input.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      points.push_back(point);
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
    if (points.empty()) {
      return 0;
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

  // компиляция
  {
    const auto vertex_source = ReadShader(
        SHADER_DIR "/"
        "point.vert");
    auto fragment_source = ReadShader(
        SHADER_DIR "/"
        "point.frag");
    const char* vertex_text = vertex_source.c_str();
    const char* fragment_text = fragment_source.c_str();

    unsigned int vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex_shader, 1, &vertex_text, nullptr);
    glCompileShader(vertex_shader);

    unsigned int fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment_shader, 1, &fragment_text, nullptr);
    glCompileShader(fragment_shader);

    int success;
    char message[1024];

    glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &success);
    if (!success) {
      glGetShaderInfoLog(vertex_shader, sizeof(message), nullptr, message);
      std::cout << message << '\n';
      return 1;
    }
    glGetShaderiv(fragment_shader, GL_COMPILE_STATUS, &success);
    if (!success) {
      glGetShaderInfoLog(fragment_shader, sizeof(message), nullptr, message);
      std::cout << message << '\n';
      return 1;
    }

    program = glCreateProgram();
    glAttachShader(program, vertex_shader);
    glAttachShader(program, fragment_shader);
    glLinkProgram(program);

    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
      glGetProgramInfoLog(program, sizeof(message), nullptr, message);
      std::cout << message << '\n';
      return 1;
    }

    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);
    glUseProgram(program);
  }

  float light_positions[5][3] = {
      {0.0f, 2.0f, 0.0f},
      {0.0f, 3.0f, -1.0f},
      {0.0f, -1.0f, -1.0f},
      {1.0f, 0.0f, -1.0f},
      {-1.0f, 0.0f, -1.0f}};
  int light_location = glGetUniformLocation(program, "light_positions[0]");
  glUniform3fv(light_location, 5, &light_positions[0][0]);

  // буффера
  {
    glGenVertexArrays(1, &parray);
    glGenBuffers(1, &pbuf);
    glBindVertexArray(parray);
    glBindBuffer(GL_ARRAY_BUFFER, pbuf);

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
  angleY_location = glGetUniformLocation(program, "angleY");
  angleX_location = glGetUniformLocation(program, "angleX");


  while (!glfwWindowShouldClose(window)) {
    // обработка конопок
    {
      glfwPollEvents();
      double now = glfwGetTime();
      float delta = static_cast<float>(now - previous_time);
      previous_time = now;

      if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
        angleY -= delta;
        glUniform1f(angleY_location, angleY);
      }
      if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
        angleY += delta;
        glUniform1f(angleY_location, angleY);
      }
      if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
        angleX -= delta;
        glUniform1f(angleX_location, angleX);
      }
      if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
        angleX += delta;
        glUniform1f(angleX_location, angleX);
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

    //

    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(program);
    glBindVertexArray(parray);
    glPointSize(20.0f);
    glDrawArrays(GL_POINTS, 0, points.size());
    // glDrawArrays(GL_POINTS, 0, 1000);
    glfwSwapBuffers(window);
    
  }
  glDeleteBuffers(1, &pbuf);
  glDeleteVertexArrays(1, &parray);
  glDeleteProgram(program);
  glfwDestroyWindow(window);
  glfwTerminate();
}
