#include "../../../../headers/primitives/vulkan.hpp"

void vulkan_create_command_buffer (
  VkDevice& device,
  VkCommandPool& command_pool,
  VkCommandBuffer& command_buffer,
  int* error
) {
  VkCommandBufferAllocateInfo alloc_info {
    .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
    .pNext = nullptr,
    .commandPool = command_pool,
    .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
    .commandBufferCount = 1
  };

  if (vkAllocateCommandBuffers(device, &alloc_info, &command_buffer) != VK_SUCCESS) {
    *error = -1;
  } else {
    *error = 0;
  }
}
