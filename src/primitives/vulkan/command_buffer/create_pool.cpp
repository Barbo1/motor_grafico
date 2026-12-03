#include "../../../../headers/primitives/vulkan.hpp"

void vulkan_create_command_pool (
  // in.
  VkDevice& device, 
  uint32_t qfamily,

  // out.
  VkCommandPool& command_pool,
  int* error
) {
  VkCommandPoolCreateInfo comm_pool_info {
    .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .queueFamilyIndex = qfamily
  };

  if (vkCreateCommandPool(device, &comm_pool_info, nullptr, &command_pool) != VK_SUCCESS) {
    *error = -1;
  } else {
    *error = 0;
  }
}
