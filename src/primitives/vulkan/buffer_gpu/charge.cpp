#include "../../../../headers/primitives/vulkan.hpp"

#include <vulkan/vulkan_core.h>
#include <cstring>

void vulkan_charge_buffer (
  VkDevice& device, 
  VkDeviceMemory& memdev, 
  BufferGPU& buffer,
  void* data, 
  std::size_t many_bytes,
  int* error
) {
  void* data_pointer;
  VkResult res;
  if ((res = vkMapMemory(device, memdev, buffer.offset, many_bytes, 0, &data_pointer)) != VK_SUCCESS) {
    *error = -1;
  } else {
    *error = 0;
    memcpy(data_pointer, data, many_bytes);
    vkUnmapMemory(device, memdev);
  }
}
