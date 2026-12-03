#include "../../../../headers/primitives/vulkan.hpp"

void vulkan_create_descriptor_layout (
  VkDevice& device, const std::vector<VkDescriptorSetLayoutBinding>& descriptor,
  VkDescriptorSetLayout& desc, int* error
) {
  VkDescriptorSetLayoutCreateInfo descriptor_set {};
  descriptor_set.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
  descriptor_set.bindingCount = static_cast<uint32_t>(descriptor.size());
  descriptor_set.pBindings = descriptor.data();

  if (vkCreateDescriptorSetLayout(device, &descriptor_set, nullptr, &desc) != VK_SUCCESS) {
    *error = -1;
  } else {
    *error = 0;
  }
}
