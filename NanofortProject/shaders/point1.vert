#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
out vec3 point_normal;

uniform float angleY;
uniform float angleX;
uniform vec3 camera_position;
uniform float aspect;
uniform float view_size;
uniform float near_plane;
uniform float far_plane;

out vec3 point_position;

void main() {
  vec3 p = position;
  p.y = cos(angleX) * position.y - sin(angleX) * position.z;
  p.z = sin(angleX) * position.y + cos(angleX) * position.z;
  vec3 pX = p;
  p.x = cos(angleY) * pX.x + sin(angleY) * pX.z;
  p.z = -sin(angleY) * pX.x + cos(angleY) * pX.z;
  vec3 view_position = p - camera_position;
  gl_Position = vec4(view_position.x / (view_size * aspect),
                     view_position.y / view_size,
                     2.0 * (view_position.z - near_plane) /
                         (far_plane - near_plane) - 1.0,
                     1.0);
  point_position = p;

  vec3 n = normal;
  n.y = cos(angleX) * normal.y - sin(angleX) * normal.z;
  n.z = sin(angleX) * normal.y + cos(angleX) * normal.z;
  vec3 nX = n;
  n.x = cos(angleY) * nX.x + sin(angleY) * nX.z;
  n.z = -sin(angleY) * nX.x + cos(angleY) * nX.z;
  point_normal = n;
}
