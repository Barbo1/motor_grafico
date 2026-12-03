#version 450

layout(location = 0) out uint group_index;

layout(set = 0, binding = 0, std430) readonly buffer Points {
  vec2 point[];
};

layout(set = 0, binding = 1, std430) readonly buffer GroupNumber {
  uint group_number[];
};

void main() {
  gl_Position = vec4(point[gl_VertexIndex], 0.0, 1.0);
  group_index = group_number[gl_VertexIndex / 2];
}
