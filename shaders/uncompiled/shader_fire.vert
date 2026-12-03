#version 450

struct complete_curve {
  vec2 A, B, C, D;
};

struct FireFigure {
  vec2 pos, dims, dims_min, dims_max;
  vec4 outer, inner;
  complete_curve fire_data[8];
};

layout (set = 0, binding = 0, std430) readonly buffer FireInfo {
  FireFigure elems[];
};

layout (location = 0) out uint index;

void main () {
  uint id = gl_VertexIndex / 2;
  if (gl_VertexIndex % 2 == 0) {
    gl_Position = vec4(elems[id].dims_min, 0.0, 1.0);
  } else {
    gl_Position = vec4(elems[id].dims_max, 0.0, 1.0);
  }
  index = id;
}
