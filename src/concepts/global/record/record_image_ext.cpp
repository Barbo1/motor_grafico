#include "../../../../headers/concepts/global.hpp"
#include <cstdint>
#include <sys/types.h>

void Global::record_image_ext (
  ImageGPU& image, 
  int32_t image_index, 
  AngDir2 position, 
  float alpha, 
  float scale, 
  int* error
) {

  if (image_index == -1) {
    if (error != nullptr) 
      *error = 1;
    return;
  } else if (error != nullptr) {
    *error = 0;
  }

  if (image.extension == nullptr) {
    int inner_error;
    vulkan_extend_images(this->device, image, this->swap_chain_info, &inner_error);
    if (inner_error < 0) {
      if (error != nullptr)
        *error = -1; 
      return;
    }
  }

  uint32_t buffer_index;
  if (this->image_index_mapping.contains (image_index)) {
    buffer_index = this->image_index_mapping.find (image_index)->second;
  } else {
    buffer_index = this->ext_samplers.size ();
    this->image_index_mapping.insert ({image_index, buffer_index});
    this->ext_samplers.push_back ({
      .sampler = image.extension->sampler,
      .imageView = image.extension->view,
      .imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL
    });
  }

  InfoImages info;
  info.position.store (position);
  info.dimention.store (Dir2(image.width, image.height) * 0.5f);
  info.angle = position.a ();
  info.alpha = alpha;
  info.scale = scale;
  info.index = buffer_index;
  this->ext_images_info.push_back (info);
}
