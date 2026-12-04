#pragma once
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <vector>
#include <glad/gl.h>

class ShaderPrograms {
 public:
  ShaderPrograms() {
    glGenVertexArrays(1, &parray_);
    glGenBuffers(1, &pbuf_);
    for (int i = 0; i < 4; ++i) {
      vertex_shaders_[i] = glCreateShader(GL_VERTEX_SHADER);
      fragment_shaders_[i] = glCreateShader(GL_FRAGMENT_SHADER);
      programs_[i] = glCreateProgram();
      glAttachShader(programs_[i], vertex_shaders_[i]);
      glAttachShader(programs_[i], fragment_shaders_[i]);
    }
  }
  ShaderPrograms(const ShaderPrograms&) = delete;
  ShaderPrograms& operator=(const ShaderPrograms&) = delete;
  ~ShaderPrograms() {
    glDeleteVertexArrays(1, &parray_);
    glDeleteBuffers(1, &pbuf_);
    glUseProgram(0);
    for (int i = 0; i < 4; ++i) {
      glDeleteProgram(programs_[i]);
      glDeleteShader(vertex_shaders_[i]);
      glDeleteShader(fragment_shaders_[i]);
    }
  }
  unsigned int operator[](int index) const { return programs_[index]; }
  unsigned int pbuf() const { return pbuf_; }
  unsigned int parray() const { return parray_; }
  void Compile() {

    for (int i = 0; i < 4; ++i) {
      std::string name = i == 3 ? "light" : "point" + std::to_string(i + 1);
      const auto vertex_source = ReadShader(SHADER_DIR "/" + name + ".vert");
      auto fragment_source = ReadShader(SHADER_DIR "/" + name + ".frag");
      const char* vertex_text = vertex_source.c_str();
      const char* fragment_text = fragment_source.c_str();

      unsigned int vertex_shader = vertex_shaders_[i];
      glShaderSource(vertex_shader, 1, &vertex_text, nullptr);
      glCompileShader(vertex_shader);

      unsigned int fragment_shader = fragment_shaders_[i];
      glShaderSource(fragment_shader, 1, &fragment_text, nullptr);
      glCompileShader(fragment_shader);

      int success;
      char message[1024];

      glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &success);
      if (!success) {
        glGetShaderInfoLog(vertex_shader, sizeof(message), nullptr, message);
        throw std::runtime_error(name + ": " + message);
      }
      glGetShaderiv(fragment_shader, GL_COMPILE_STATUS, &success);
      if (!success) {
        glGetShaderInfoLog(fragment_shader, sizeof(message), nullptr, message);
        throw std::runtime_error(name + ": " + message);
      }

      unsigned int program = programs_[i];
      glLinkProgram(program);

      glGetProgramiv(program, GL_LINK_STATUS, &success);
      if (!success) {
        glGetProgramInfoLog(program, sizeof(message), nullptr, message);
        throw std::runtime_error(name + ": " + message);
      }

    }

  }
 private:
  unsigned int pbuf_ = 0;
  unsigned int parray_ = 0;
  std::vector<unsigned int> programs_ = std::vector<unsigned int>(4, 0);
  std::vector<unsigned int> vertex_shaders_ = std::vector<unsigned int>(4, 0);
  std::vector<unsigned int> fragment_shaders_ = std::vector<unsigned int>(4, 0);
  std::string ReadShader(const std::string& path) {
    std::ifstream input(path);
    if (!input) {
      throw std::runtime_error("Cannot open shader: " + path);
    }

    std::ostringstream source;
    source << input.rdbuf();
    return source.str();
  }

};
