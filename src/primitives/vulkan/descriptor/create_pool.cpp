#include "../../../../headers/primitives/vulkan.hpp"
#include <vulkan/vulkan_core.h>

void vulkan_create_descriptor_pool (
  VkDevice& device, 
  VkDescriptorPool& descriptor_pool, 
  uint32_t max_descriptors, 
  uint32_t max_image_samplers, 
  int* error
) {
  VkDescriptorPoolSize descriptor_pool_size[2] { 
    {
      .type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
      .descriptorCount = max_descriptors
    }, {
      .type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
      .descriptorCount = max_image_samplers
    }
  };

  VkDescriptorPoolCreateInfo descriptor_pool_info {};
  descriptor_pool_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
  descriptor_pool_info.maxSets = MAXSET;
  descriptor_pool_info.poolSizeCount = 2;
  descriptor_pool_info.pPoolSizes = descriptor_pool_size;

  if (vkCreateDescriptorPool(device, &descriptor_pool_info, nullptr, &descriptor_pool) != VK_SUCCESS) {
    *error = -1;
  } else {
    *error = 0;
  }
}
