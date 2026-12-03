#include "../../../../headers/concepts/global.hpp"

void Global::add_descriptor (uint32_t pipeline_index, uint32_t many_allocs, int* error) {
  for (uint32_t i = 0; i < many_allocs; i++) {
    this->descriptors.push_back({});
    vulkan_create_descriptor_set (
      this->device,
      this->descriptor_pool, 
      this->pipeline[pipeline_index].layout_for_descriptor, 
      this->descriptors.back(),
      error
    );
  }
}
