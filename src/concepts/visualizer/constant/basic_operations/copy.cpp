#include "../../../../../headers/concepts/visualizer.hpp"
#include <vulkan/vulkan_core.h>

template <VisualType T>
Visualizer<T> Visualizer<T>::copy (Global* glb, int* error) const {
  Visualizer<T> ret;
  ret.alpha = 1.f;

  std::size_t size = this->texture.height * this->texture.width * sizeof(uint32_t);
  ret.texture = vulkan_create_image (
    glb->device, 
    glb->memdev, 
    glb->swap_chain_info,
    this->texture.height, 
    this->texture.width, 
    size, 
    glb->actual_offset, 
    error
  );
  if (*error < 0) { *error = -1; return ret; }

  vulkan_copy_image (
    this->texture.image,
    ret.texture.image,
    glb->command_buffers[glb->current_command_buffer].command_buffer,
    Dir2(this->texture.width, this->texture.height)
  );
  if (*error < 0) { *error = -2; return ret; }

  ret.index = glb->new_index_image ();
  return ret;
}

template Visualizer<FIG_CONSTANT> Visualizer<FIG_CONSTANT>::copy (Global* glb, int* error) const;
