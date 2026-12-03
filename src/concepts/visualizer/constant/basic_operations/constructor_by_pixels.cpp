#include "../../../../../headers/concepts/visualizer.hpp"
#include <SDL2/SDL_render.h>

template<>
Visualizer<FIG_CONSTANT>::Visualizer (Global* glb, int height, int width, Uint32* pixels, int* error) noexcept {
  this->index = -1;
  this->alpha = 1.f;

  std::size_t size = height * width * sizeof(uint32_t);
  this->texture = vulkan_create_image(
    glb->device, 
    glb->memdev, 
    glb->swap_chain_info,
    height, 
    width, 
    size, 
    glb->actual_offset, 
    error
  );
  if (*error < 0) { *error = -1; return; }

  vulkan_charge_image(
    glb->device, 
    glb->memdev, 
    glb->swap_chain_info,
    this->texture, 
    (void*)pixels, 
    size, 
    error
  );
  if (*error < 0) { *error = -2; return; }

  this->index = glb->new_index_image ();
}
