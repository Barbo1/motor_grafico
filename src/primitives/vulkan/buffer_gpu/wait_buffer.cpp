#include "../../../../headers/primitives/vulkan.hpp"

void vulkan_wait_buffer_ready (VkDevice& device, BufferGPU& buffer, int* error) {
  VkSemaphoreWaitInfo wait_info {
    .sType = VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO,
    .pNext = nullptr,
    .flags = 0,
    .semaphoreCount = 1,
    .pSemaphores = &buffer.semaphore.semaphore,
    .pValues = &buffer.semaphore.timeline
  };
  if (vkWaitSemaphores(device, &wait_info, UINT64_MAX) != VK_SUCCESS) {
    *error = -1;
  } else {
    *error = 0;
  }
}
