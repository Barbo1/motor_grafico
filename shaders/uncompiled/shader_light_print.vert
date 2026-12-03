#version 450

vec4 points [6] = {
  vec4(-1.0, -1.0, 0.0, 1.0), 
  vec4(-1.0, 1.0, 0.0, 1.0), 
  vec4(1.0, -1.0, 0.0, 1.0), 
  vec4(1.0, -1.0, 0.0, 1.0), 
  vec4(-1.0, 1.0, 0.0, 1.0), 
  vec4(1.0, 1.0, 0.0, 1.0)
};

void main () {
  gl_Position = points[gl_VertexIndex];
}
