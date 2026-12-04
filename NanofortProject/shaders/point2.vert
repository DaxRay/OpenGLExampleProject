#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec3 point_position;
out vec3 point_normal;

void main() {
  vec4 world_position = model * vec4(position, 1.0);
  point_position = world_position.xyz;
  point_normal = mat3(model) * normal;
  gl_Position = projection * view * world_position;
}
