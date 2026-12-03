#version 450

layout(location = 0) flat in uint group_index_out;
layout(location = 0) out vec4 out_color;

struct group_info {
  vec4 focal_line;
  vec4 light_color;
  vec2 light_pos;
  vec2 light_pos_norm;
  float intensity;
  float attenuation;
  uint type;
};

layout(set = 0, binding = 2, std430) readonly buffer Groups {
  group_info groups[];
};

void main() {
  group_info group = groups[group_index_out];
  vec2 dist = gl_FragCoord.xy - group.light_pos;
  float alpha = group.intensity / fma(group.attenuation, dot(dist, dist), 1.0);
  out_color = vec4(group.light_color.xyz * alpha, 1.f - alpha);
}
