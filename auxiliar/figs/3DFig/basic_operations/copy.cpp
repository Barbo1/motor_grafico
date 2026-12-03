#include "../../../../../headers/concepts/visualizer.hpp"

Visualizer<D3FIG> Visualizer<D3FIG>::copy () {
  Visualizer<D3FIG> ret;
  ret.texture = this->texture;
  ret.info = this->info;
  return ret;
}
