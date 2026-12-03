#include "../../../../../headers/concepts/visualizer.hpp"

template <VisualType T>
Visualizer<T>::Visualizer () noexcept {
  this->texture.height = 0;
  this->texture.width = 0;
  this->texture.offset = 0;
  this->texture.size = 0;
  this->texture.extension = nullptr;
  this->index = -1;
  this->alpha = 0.f;
}

template Visualizer<FIG_CONSTANT>::Visualizer ();
