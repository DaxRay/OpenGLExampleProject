#include "ShaderProgram.h"
#include <array>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <glad/gl.h>


ShaderProgram::ShaderProgram() {
  vertex_shader_ = glCreateShader(GL_VERTEX_SHADER);
  fragment_shader_ = glCreateShader(GL_FRAGMENT_SHADER);
  program_ = glCreateProgram();
  glAttachShader(program_, vertex_shader_);
  glAttachShader(program_, fragment_shader_);
}

ShaderProgram::~ShaderProgram() {
  glUseProgram(0);
  glDeleteProgram(program_);
  glDeleteShader(vertex_shader_);
  glDeleteShader(fragment_shader_);
}

void ShaderProgram::Compile(const std::string& vertex_path,
             const std::string& fragment_path) {
  CompileShader(vertex_shader_, vertex_path);
  CompileShader(fragment_shader_, fragment_path);
  glLinkProgram(program_);
  int success = 0;
  glGetProgramiv(program_, GL_LINK_STATUS, &success);
  if (!success) {
    std::array<char, kMessageSize> message{};
    glGetProgramInfoLog(program_, kMessageSize, nullptr, message.data());
    throw std::runtime_error(vertex_path + " + " + fragment_path + ": " +
                             message.data());
  }
}

void ShaderProgram::Use() const { glUseProgram(program_); }

unsigned int ShaderProgram::id() const { return program_; }

std::string ShaderProgram::ReadShader(const std::string& path) const {
  std::ifstream input(path);
  if (!input) {
    throw std::runtime_error("Cannot open shader: " + path);
  }
  std::ostringstream source;
  source << input.rdbuf();
  return source.str();
}

void ShaderProgram::CompileShader(unsigned int shader, const std::string& path) const {
  const std::string source = ReadShader(path);
  const char* text = source.c_str();
  glShaderSource(shader, 1, &text, nullptr);
  glCompileShader(shader);
  int success = 0;
  glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
  if (!success) {
    std::array<char, kMessageSize> message{};
    glGetShaderInfoLog(shader, kMessageSize, nullptr, message.data());
    throw std::runtime_error(path + ": " + message.data());
  }
}
