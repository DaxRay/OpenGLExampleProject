#pragma once
#include <string>

class ShaderProgram {
 public:
  ShaderProgram();

  ShaderProgram(const ShaderProgram&) = delete;
  ShaderProgram& operator=(const ShaderProgram&) = delete;
  ShaderProgram(ShaderProgram&&) = delete;
  ShaderProgram& operator=(ShaderProgram&&) = delete;

  ~ShaderProgram();

  void Compile(const std::string& vertex_path,
               const std::string& fragment_path);

  void Use() const;
  unsigned int id() const;

 private:
  static constexpr int kMessageSize = 1024;
  unsigned int program_ = 0;
  unsigned int vertex_shader_ = 0;
  unsigned int fragment_shader_ = 0;

  std::string ReadShader(const std::string& path) const;

  void CompileShader(unsigned int shader, const std::string& path) const;
};
