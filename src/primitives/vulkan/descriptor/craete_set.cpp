#include "../../../../headers/primitives/vulkan.hpp"

void vulkan_create_descriptor_set (
  VkDevice& device, VkDescriptorPool& descriptor_pool, VkDescriptorSetLayout& layout_for_descriptor, 
  VkDescriptorSet& descriptor_set, int* error
) {
  VkDescriptorSetAllocateInfo descriptor_set_info {
    .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
    .pNext = nullptr,
    .descriptorPool = descriptor_pool,
    .descriptorSetCount = 1,
    .pSetLayouts = &layout_for_descriptor
  };
  VkResult res = vkAllocateDescriptorSets(device, &descriptor_set_info, &descriptor_set);
  if (res != VK_SUCCESS) {
    *error = -1;
  } else {
    *error = 0;
  }
}
