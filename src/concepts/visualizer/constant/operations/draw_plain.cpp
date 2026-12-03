#include "../../../../../headers/concepts/visualizer.hpp"
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>

// void draw (const AngDir2 & position, float scale = 1.0f) const;
template <VisualType T>
void Visualizer<T>::draw_plain (Global* glb, const AngDir2 & position) {
  glb->record_image(this->texture, position);
}

template void Visualizer<FIG_CONSTANT>::draw_plain (Global* glb, const AngDir2 & position);
