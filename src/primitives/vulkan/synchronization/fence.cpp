#include "../../../../headers/primitives/vulkan.hpp"

void vulkan_create_fence (VkDevice& device, VkFence& fence, int* error) {
  VkFenceCreateInfo fence_info {
    .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
    .pNext = nullptr,
    .flags = VK_FENCE_CREATE_SIGNALED_BIT
  };
  if (vkCreateFence(device, &fence_info, nullptr, &fence) != VK_SUCCESS) {
    *error = -1;
  } else {
    *error = 0;
  }
}
