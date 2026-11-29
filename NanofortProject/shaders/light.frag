#version 330 core
out vec4 color;
void main() {
  vec2 p = gl_PointCoord * 2.0 - 1.0;
  if (dot(p, p) > 1.0) discard;
  color = vec4(1.0, 1.0, 0.0, 1.0);
}