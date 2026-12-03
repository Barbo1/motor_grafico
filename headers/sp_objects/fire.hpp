#pragma once

#include "../primitives/vectors.hpp"

#include <array>

struct FireFigure {
  MemDir2 pos, dims, dims_min, dims_max;
  MemDir4 outer_color, inner_color;
  std::array<std::array<MemDir2, 4>, 8> fire_data;

  FireFigure (float q, MemDir2 pos, MemDir2 dims, MemDir2 screen2, MemDir4 outer_color, MemDir4 inner_color);
};
