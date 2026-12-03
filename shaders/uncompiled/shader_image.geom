#version 450

layout (lines) in;
layout (triangle_strip, max_vertices=6) out;

layout (location = 0) flat in uint indeces[];
layout (location = 0) out uint out_index;
layout (location = 1) out vec2 out_dirs[3];

layout (push_constant) uniform Pushconstants {
  vec2 resolution2;
} pc;

void main () {
  vec2 pos = gl_in[0].gl_Position.xy;
  float alpha = gl_in[0].gl_Position.z;
  vec2 dim = gl_in[1].gl_Position.xy;
  float angle = gl_in[1].gl_Position.z;

  float cos = cos(angle);
  float sin = sin(angle);
  mat2 rotation = mat2(cos, -sin, sin, cos);

  vec2 dim2 = vec2(-dim.x, dim.y);
  vec2 p00 = pos - rotation * dim;
  vec2 p01 = pos + rotation * dim2;
  vec2 p10 = pos - rotation * dim2;
  vec2 p11 = pos + rotation * dim;

  // -------------------------------------
  // -------------------------------------

  gl_Position = vec4((p00 - pc.resolution2) / pc.resolution2, 0.0, 1.0);
  out_index = indeces[0];
  out_dirs[0] = p10 - p00;
  out_dirs[1] = p01 - p00;
  out_dirs[2] = p00;
  EmitVertex();

  gl_Position = vec4((p10 - pc.resolution2) / pc.resolution2, 0.0, 1.0);
  out_index = indeces[0];
  out_dirs[0] = p10 - p00;
  out_dirs[1] = p01 - p00;
  out_dirs[2] = p00;
  EmitVertex();

  gl_Position = vec4((p01 - pc.resolution2) / pc.resolution2, 0.0, 1.0);
  out_index = indeces[0];
  out_dirs[0] = p10 - p00;
  out_dirs[1] = p01 - p00;
  out_dirs[2] = p00;
  EmitVertex();

  EndPrimitive();

  // -------------------------------------
  // -------------------------------------

  gl_Position = vec4((p11 - pc.resolution2) / pc.resolution2, 0.0, 1.0);
  out_index = indeces[0];
  out_dirs[0] = p10 - p00;
  out_dirs[1] = p01 - p00;
  out_dirs[2] = p00;
  EmitVertex();

  gl_Position = vec4((p10 - pc.resolution2) / pc.resolution2, 0.0, 1.0);
  out_index = indeces[0];
  out_dirs[0] = p10 - p00;
  out_dirs[1] = p01 - p00;
  out_dirs[2] = p00;
  EmitVertex();

  gl_Position = vec4((p01 - pc.resolution2) / pc.resolution2, 0.0, 1.0);
  out_index = indeces[0];
  out_dirs[0] = p10 - p00;
  out_dirs[1] = p01 - p00;
  out_dirs[2] = p00;
  EmitVertex();

  EndPrimitive();
}
