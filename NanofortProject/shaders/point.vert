#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
out vec3 point_normal;

uniform float angleY;

out vec3 point_position;

void main() {
  vec3 p = position;
  p.x = cos(angleY) * position.x + sin(angleY) * position.z;
  p.z = -sin(angleY) * position.x + cos(angleY) * position.z;
  gl_Position = vec4(p, 1.0);
  point_position = p;
  vec3 n = normal;
  n.x = cos(angleY) * normal.x + sin(angleY) * normal.z;
  n.z = -sin(angleY) * normal.x + cos(angleY) * normal.z;
  point_normal = n;
}
