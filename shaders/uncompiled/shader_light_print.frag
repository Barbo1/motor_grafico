#version 450

layout (location = 0) out vec4 color;
layout (set = 0, binding = 0) uniform sampler2D images[2];

void main () {
  ivec2 pos = ivec2(gl_FragCoord.xy);
  vec4 color0 = texelFetch(images[0], pos, 0);
  vec4 color1 = texelFetch(images[1], pos, 0);
  color = vec4(
    color0.rgb * color0.a + color1.rgb * (1.0 - color0.a),
    color0.a + color1.a * (1.0 - color0.a)
  );
}
