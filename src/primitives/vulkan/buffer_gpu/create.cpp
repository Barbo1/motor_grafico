#include "../../../../headers/primitives/vulkan.hpp"

BufferGPU vulkan_create_buffer_s2t (
  VkDevice& device, 
  VkDeviceMemory& memdev, 
  uint32_t queue_number,
  std::size_t size, 
  std::size_t workload_size,
  std::size_t& actual_offset,
  int* error
) {

  // create buffer.
  VkBuffer buff;
  BufferGPU ret;
  VkBufferCreateInfo buffer_info {
    .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
    .pNext = nullptr,
    .flags = VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT,
    .size = size,
    .usage = 
      VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | 
      VK_BUFFER_USAGE_TRANSFER_SRC_BIT | 
      VK_BUFFER_USAGE_TRANSFER_DST_BIT |
      VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
    .sharingMode = VK_SHARING_MODE_CONCURRENT,
    .queueFamilyIndexCount = 1,
    .pQueueFamilyIndices = &queue_number
  };
  if (vkCreateBuffer(device, &buffer_info, nullptr, &buff) != VK_SUCCESS) {
    *error = -1;
    return ret;
  }

  // deduce information.
  VkMemoryRequirements info;
  vkGetBufferMemoryRequirements(device, buff, &info);

  std::size_t new_size = std::max(info.size, buffer_info.size);
  new_size += workload_size - (new_size % workload_size);
  std::size_t new_offset = actual_offset + ((info.alignment - 1) & ~(actual_offset - 1));

  if (vkBindBufferMemory(device, buff, memdev, new_offset) != VK_SUCCESS) {
    vkDestroyBuffer(device, buff, nullptr);
    *error = -2;
  } else {
    ret = BufferGPU {
      .data = buff,
      .semaphore {
        .semaphore = VkSemaphore{},
        .timeline = 0
      },
      .size = new_size,
      .real_size = size,
      .offset = new_offset,
      .optype = BOTInvalid
    };

    vulkan_create_semaphore_counting (device, ret.semaphore.semaphore, error);
    if (*error < 0) {
      vkDestroyBuffer(device, buff, nullptr);
      *error = -3;
    } else {
      actual_offset = new_offset + new_size;
      *error = 0;
    }
  }

  return ret;
}
