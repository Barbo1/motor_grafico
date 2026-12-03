#include "../../../../headers/concepts/image_modifier.hpp"
#include <SDL2/SDL_stdinc.h>

Visualizer<FIG_CONSTANT> ImageModifier::cast (Global* glb, int* error) {
  Visualizer<FIG_CONSTANT> ret = Visualizer<FIG_CONSTANT> ();

  std::size_t size = this->texture->h * this->texture->w * sizeof(uint32_t);
  ret.texture = vulkan_create_image(
    glb->device, 
    glb->memdev, 
    glb->swap_chain_info,
    this->texture->h, 
    this->texture->w, 
    size, 
    glb->actual_offset, 
    error
  );
  if (*error < 0) {
    *error = -1;
    return ret;
  }

  vulkan_charge_image(
    glb->device, 
    glb->memdev, 
    glb->swap_chain_info,
    ret.texture, 
    (void*)this->texture->pixels, 
    size, 
    error
  );
  if (*error < 0) {
    *error = -2;
    return ret;
  }

  ret.alpha = 1.0;
  ret.index = glb->new_index_image();

  return ret;
}
