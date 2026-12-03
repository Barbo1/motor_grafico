#include "../../../../../headers/concepts/visualizer.hpp"

Visualizer<D3FIG>::Visualizer () noexcept {
  this->info = std::make_shared<Info>();
}
