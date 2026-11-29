#version 330 core

out vec4 color;

in vec3 point_position;
in vec3 point_normal;

uniform vec3 light_positions[5];
uniform float point_radius;
uniform float depth_scale;

void main() {
  vec2 position = gl_PointCoord * 2.0 - 1.0;
  float r2 = dot(position, position);
  if (r2 > 1.0) {
    discard;
  }

  float z = sqrt(max(1.0 - r2, 0.0));
  gl_FragDepth = gl_FragCoord.z - z * point_radius * depth_scale;
  vec3 n = vec3(position.x, -position.y, -z);

  float power = 0.0;
  for (int i = 0; i < 2; ++i) {
    vec3 to_light = light_positions[i] - point_position;
    float dist = dot(to_light, to_light);
    float h = clamp(4.0 / max(dist, 0.0001), 0.0, 1.0);
    vec3 light_direction = to_light / max(length(to_light), 0.0001);
    // float d = max(dot(n, light_direction), 0.05
    float d = max(abs(dot(n, light_direction)), 0.05);
    // float power = i == 0 ? 1.0 : 0.5;
    power += h * d;
  }

  power = clamp(power, 0.0, 1.0);
  color = vec4(vec3(1.0, 0.5, 0.0) * power, 0.0);
}
