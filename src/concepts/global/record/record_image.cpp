#include "../../../../headers/concepts/global.hpp"

void Global::record_image (const ImageGPU& image, Dir2 position) {
  Dir2 gen_dims = Dir2(image.width >> 1, image.height >> 1);
  VkImage* canvas;
  if (this->c_print_image == nullptr) {
    canvas = &this->swap_chain_info.swap_chain_image[this->current_image];
  } else {
    canvas = &this->c_print_image->image;
  }

  vulkan_print_image (
    image.image,
    *canvas,
    this->command_buffers[this->current_command_buffer].command_buffer,
    position,
    gen_dims,
    gen_dims
  );
}
