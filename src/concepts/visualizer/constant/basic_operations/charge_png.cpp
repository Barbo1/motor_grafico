#include "../../../../../headers/concepts/visualizer.hpp"
#include "../../../../../headers/concepts/global.hpp"
#include "../../../../../headers/primitives/file_processing.hpp"

template<>
Visualizer<FIG_CONSTANT>::Visualizer (Global* glb, const std::string& path, int* error) noexcept {
  this->index = -1;
  this->alpha = 1.f;
  
  int width, height;
  uint32_t* pixels = charging_PNG_to_memory(path, width, height);
  if (pixels == nullptr) { *error = -1; return; }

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
  if (*error < 0) { *error = -2; return; }

  vulkan_charge_image(
    glb->device, 
    glb->memdev, 
    glb->swap_chain_info,
    this->texture, 
    (void*)pixels, 
    size, 
    error
  );
  if (*error < 0) { *error = -3; return; }

  this->index = glb->new_index_image ();
}
