#version 330 core
layout(location = 0) in vec3 position;
uniform vec3 camera_position;
uniform float aspect;
uniform float view_size;
uniform float near_plane;
uniform float far_plane;
void main() {
  vec3 p = position - camera_position;
  gl_Position = vec4(p.x / (view_size * aspect), p.y / view_size,
                    2.0 * (p.z - near_plane) / (far_plane - near_plane) - 1.0,
                    1.0);
}