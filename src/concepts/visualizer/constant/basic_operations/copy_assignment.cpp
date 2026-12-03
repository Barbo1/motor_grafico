#include "../../../../../headers/concepts/visualizer.hpp"

template <VisualType T>
Visualizer<T> & Visualizer<T>::operator= (const Visualizer& texture) noexcept {
  this->texture = texture.texture;
  this->index = texture.index;
  this->alpha = texture.alpha;
  return *this;
}

template Visualizer<FIG_CONSTANT> & Visualizer<FIG_CONSTANT>::operator= (const Visualizer& texture);
