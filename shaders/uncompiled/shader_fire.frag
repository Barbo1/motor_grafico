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

layout (location = 0) flat in uint index;
layout (location = 0) out vec4 out_color;

float cbrt(float x) {
  return sign(x) * pow(abs(x), 0.3333333);
}

void main () {
  FireFigure info = elems[index];
  uint cond = 0;
  float max_dist = length(info.dims);
  float dist = max_dist;
  for (uint i = 0; i < 8; ++i) {
    complete_curve curve = info.fire_data[i];
    float t;
    if (-0.01 < curve.A.y && curve.A.y < 0.01)
      t = 0.5 * (curve.C.y - gl_FragCoord.y) / curve.B.y;
    else {
      float aux = fma(gl_FragCoord.y, curve.A.y, curve.D.y);
      if (aux < 0)
        continue;
      t = (curve.B.y - sqrt(aux)) / curve.A.y;
    }

    float Px = fma(fma(curve.A.x, t, -2.f * curve.B.x), t, curve.C.x);
    float diff = gl_FragCoord.x - Px;

    uint inner_or_outer = i / 4;
    uint between_01 = ((-0.2f < t && t < 1.2f) ? 2u : 0u) >> inner_or_outer;
    uint direction = floatBitsToUint(diff) >> (30 + inner_or_outer);

    cond |= (direction ^ inner_or_outer) & between_01;
    
    if (length(curve.A) < 0.0001) {

      // variables to reduce work(?)
      vec2 CX = curve.C - gl_FragCoord.xy;
      float B_len = dot(curve.B, curve.B);
      
      // find t at where X has the minimum length.
      t = 0.5 * dot(curve.B, CX) / B_len;
    } else {

      // variables to reduce work(?)
      vec2 AL = vec2(-curve.A.y, curve.A.x);
      float A_len = dot(curve.A, curve.A);
      float B_len = dot(curve.B, curve.B);
      vec2 CX = curve.C - gl_FragCoord.xy;
      float BA = dot(curve.A, curve.B);
      float BA2 = BA * BA;

      // needed variables.
      float N1 = 27.0 * A_len * (dot(AL, CX) * dot(AL, curve.B) - 2.0 * BA * B_len) + 54.0 * BA * BA2; 
      float N2 = 3.0 * A_len;
      float N3 = N2 * (dot(CX, curve.A) + 2.0 * B_len) - 9.0 * BA2;
      float N4 = cbrt(sqrt(N1 * N1 + 4 * N3 * N3 * N3) + N1);

      // find t at where X has the minimum length.
      t = (0.793700 * N4 - 1.259921 * N3 / N4 + 3 * BA) / N2;
    }

    t = max(0.0, min(1.0, t));
    vec2 P = (curve.A * t - 2.f * curve.B) * t + curve.C;
    float new_dist = distance(P, gl_FragCoord.xy);
    dist = new_dist < dist ? new_dist : dist;
  }

  float alpha = 0.0f;
  vec4 color = vec4(0.0, 0.0, 0.0, 0.0);
  if (cond == 3u) {
    alpha = dist * dist / (2 * max_dist);
    color = alpha * info.inner + (1.0 - alpha) * info.outer;
  }

  out_color = vec4(color.xyz * alpha, alpha);
}
