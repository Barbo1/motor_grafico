#include "../../../../../headers/concepts/visualizer.hpp"
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>

template <VisualType T>
void Visualizer<T>::set_alpha (float a) {
  this->alpha = a;
}

template void Visualizer<FIG_CONSTANT>::set_alpha (float a);
