#version 330 core

out vec4 color;

in vec3 point_position;
in vec3 point_normal;


void main() {
  vec3 light_position = vec3(5.0, 0.0, -2.0);
  vec3 direction = point_position - light_position;
  vec2 position = gl_PointCoord * 2.0 - 1.0;
  if (dot(position, position) > 0.5) {
  		discard;
  }
  float dist  = dot(direction, direction);
  float h = clamp(4.0 / max(dist, 0.0001), 0.0, 1.0);
  vec3 to_light = light_position - point_position;
  vec3 light_direction = to_light / max(length(to_light), 0.0001);
  vec3 n = point_normal / max(length(point_normal), 0.0001);

  float d = max(dot(n, light_direction), 0.05);
  // d = 1;

  color = vec4(1.0 * h * d, 0.5 * h * d, 0.0 * h * d, 1.0);

}
