#version 450

struct image_compund {
  vec2 position;
  vec2 dimention;
  float angle;
  float alpha;
  float scale;
  uint index;
};

layout (set = 0, binding = 0, std430) readonly buffer Info {
  image_compund images_info[];
};

layout (location = 0) flat out uint index;

void main () {
  index = gl_VertexIndex / 2;
  image_compund info = images_info[index];

  if ((gl_VertexIndex & 1) == 0) {
    gl_Position = vec4(info.position, info.alpha, 1.0);
  } else {
    gl_Position = vec4(info.dimention * info.scale, info.angle, 1.0);
  }
}
