#version 460
#extension GL_EXT_nonuniform_qualifier : require

struct image_compund {
  vec2 position;
  vec2 dimention;
  float angle;
  float alpha;
  float scale;
  uint index;
};

layout (set = 0, binding = 0, std430) readonly buffer Info { image_compund images_info[]; };
layout (set = 0, binding = 1) uniform sampler2D images[1024];

layout (location = 0) flat in uint index;
layout (location = 1) flat in vec2 dirs[3];
layout (location = 0) out vec4 out_color;

float cross2D (vec2 a, vec2 b) {
  return a.x * b.y - a.y * b.x;
}

void main () {
  vec2 v1 = dirs[0];
  vec2 v2 = dirs[1];
  vec2 p = gl_FragCoord.xy - dirs[2];
  vec2 uv = vec2(cross2D(v2, p), cross2D(p, v1)) / cross2D(v2, v1);

  vec4 color_src = texture(images[nonuniformEXT(images_info[index].index)], uv);

  float alpha = color_src.a * images_info[index].alpha;
  out_color = vec4(color_src.rgb, alpha);
}
