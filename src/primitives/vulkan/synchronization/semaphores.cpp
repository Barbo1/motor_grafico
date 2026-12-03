#include "../../../../headers/primitives/vulkan.hpp"

void vulkan_create_semaphore_binary (VkDevice& device, VkSemaphore& semaphore, int* error) {
  VkSemaphoreCreateInfo semaphores_info {
    .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0
  };
  if (vkCreateSemaphore(device, &semaphores_info, nullptr, &semaphore) != VK_SUCCESS) {
    *error = -1;
  } else {
    *error = 0;
  }
}

void vulkan_create_semaphore_counting (VkDevice& device, VkSemaphore& semaphore, int* error) {
  VkSemaphoreTypeCreateInfo semaphore_type {
    .sType = VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO_KHR,
    .pNext = nullptr,
    .semaphoreType = VK_SEMAPHORE_TYPE_TIMELINE_KHR,
    .initialValue = 0
  };
  VkSemaphoreCreateInfo semaphores_info {
    .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
    .pNext = &semaphore_type,
    .flags = 0
  };
  if (vkCreateSemaphore(device, &semaphores_info, nullptr, &semaphore) != VK_SUCCESS) {
    *error = -1;
  } else {
    *error = 0;
  }
}
