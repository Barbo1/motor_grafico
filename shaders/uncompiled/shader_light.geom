#version 450

layout (lines) in;
layout (location = 0) in uint group_index[];

layout (triangle_strip, max_vertices = 6) out;
layout (location = 0) out uint group_index_out;

struct group_info {
  vec4 focal_line;
  vec4 light_color;
  vec2 light_pos;
  vec2 light_pos_norm;
  float intensity;
  float attenuation;
  uint type;
};

layout (set = 0, binding = 2, std430) readonly buffer Groups {
  group_info groups[];
};

float cross2D (vec2 a, vec2 b) {
  return a.x * b.y - a.y * b.x;
}

void main() {
  uint index = group_index[0];
  group_info light = groups[index];

  if (light.type == 1) {
    gl_Position = vec4(light.light_pos_norm, 0.0, 1.0);
    group_index_out = index;
    EmitVertex();

    gl_Position = vec4(gl_in[0].gl_Position.xy, 0.0, 1.0);
    group_index_out = index;
    EmitVertex();

    gl_Position = vec4(gl_in[1].gl_Position.xy, 0.0, 1.0);
    group_index_out = index;
    EmitVertex();

    EndPrimitive();
    
    // -----------------------------------------------------

  } else if (light.type == 2) {
    vec2 focal_p1 = light.focal_line.xy;
    vec2 focal_p2 = light.focal_line.zw;
    vec2 segment_p1 = gl_in[0].gl_Position.xy;
    vec2 segment_p2 = gl_in[1].gl_Position.xy;

    // calculating the actual points of focal line to construct the light volume.
    
    vec2 v1 = focal_p1 - segment_p1;
    vec2 v2 = focal_p2 - segment_p2;
    vec2 u10 = focal_p2 - focal_p1;
    u10 = vec2(-u10.y, u10.x);
    vec2 u11 = light.light_pos_norm - segment_p1;
    vec2 u12 = light.light_pos_norm - segment_p2;
    focal_p1 = (dot(u10, v1) / dot(u10, u11)) * u11 + segment_p1;
    focal_p2 = (dot(u10, v2) / dot(u10, u12)) * u12 + segment_p2;

    // guessing the point that doesn't cut the the lines in the middle.
    v1 = focal_p1 - segment_p1;
    v2 = focal_p2 - segment_p2;
    vec2 b = segment_p2 - segment_p1;
    vec2 coefs = vec2(cross2D(v1, b), cross2D(v2, b)) / cross2D (v1, v2);

    vec2 guessing;
    if (0.f < coefs.x && coefs.x < 1.f && 0.f < coefs.y && coefs.y < 1.f) {
      guessing = segment_p2;
    } else {
      guessing = segment_p1;
    }

    // -----------------------------------------------------
    
    gl_Position = vec4(segment_p1, 0.0, 1.0);
    group_index_out = index;
    EmitVertex();

    gl_Position = vec4(segment_p2, 0.0, 1.0);
    group_index_out = index;
    EmitVertex();

    gl_Position = vec4(focal_p2, 0.0, 1.0);
    group_index_out = index;
    EmitVertex();

    EndPrimitive();
  
    // -----------------------------------------------------

    gl_Position = vec4(focal_p1, 0.0, 1.0);
    group_index_out = index;
    EmitVertex();

    gl_Position = vec4(focal_p2, 0.0, 1.0);
    group_index_out = index;
    EmitVertex();

    gl_Position = vec4(guessing, 0.0, 1.0);
    group_index_out = index;
    EmitVertex();

    EndPrimitive();

    // -----------------------------------------------------

  }
}
