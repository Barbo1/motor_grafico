#include "../../../../../headers/concepts/visualizer.hpp"

template <VisualType T>
Visualizer<T>::Visualizer (const Visualizer& texture) noexcept {
  this->texture = texture.texture;
  this->index = texture.index;
  this->alpha = texture.alpha;
}

template Visualizer<FIG_CONSTANT>::Visualizer (const Visualizer& texture);
