#include "../../../../../headers/concepts/visualizer.hpp"
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>

template <VisualType T>
void Visualizer<T>::draw (Global* glb, const AngDir2 & position, float scale) {
  glb->record_image_ext (this->texture, this->index, position, this->alpha, scale);
}

template void Visualizer<FIG_CONSTANT>::draw (Global* glb, const AngDir2 & position, float scale);
