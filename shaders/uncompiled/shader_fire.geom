#version 450

layout (lines) in;
layout (location = 0) in uint index[];

layout (triangle_strip, max_vertices = 6) out;
layout (location = 0) out uint index_out;

void main () {
  vec2 v1 = gl_in[0].gl_Position.xy;
  vec2 v2 = gl_in[1].gl_Position.xy;

  index_out = index[0];
  gl_Position = vec4(v1, 0.0, 1.0);
  EmitVertex();
  index_out = index[0];
  gl_Position = vec4(v2, 0.0, 1.0);
  EmitVertex();
  index_out = index[0];
  gl_Position = vec4(v1.x, v2.y, 0.0, 1.0);
  EmitVertex();
  EndPrimitive();

  index_out = index[0];
  gl_Position = vec4(v1, 0.0, 1.0);
  EmitVertex();
  index_out = index[0];
  gl_Position = vec4(v2, 0.0, 1.0);
  EmitVertex();
  index_out = index[0];
  gl_Position = vec4(v2.x, v1.y, 0.0, 1.0);
  EmitVertex();
  EndPrimitive();
}
