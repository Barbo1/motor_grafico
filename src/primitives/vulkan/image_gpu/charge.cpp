#include "../../../../headers/primitives/vulkan.hpp"
#include <cstdint>
#include <vulkan/vulkan_core.h>

void vulkan_charge_image (
  VkDevice& device, 
  VkDeviceMemory& memdev, 
  swapChainInfo& swap_chain_info,
  const ImageGPU& image,
  void* data, 
  std::size_t many_bytes,
  int* error
) {
  uint32_t* data_pointer;
  if (vkMapMemory(device, memdev, image.offset, many_bytes, 0, (void**)&data_pointer) != VK_SUCCESS) {
    *error = -1;
  } else {
    *error = 0;
    uint32_t* data_manipulator = reinterpret_cast<uint32_t*>(data);
    switch (swap_chain_info.decided_format) {
      case VK_FORMAT_B8G8R8A8_UNORM:
      case VK_FORMAT_B8G8R8A8_SRGB:
        for (uint32_t i = 0; i < many_bytes / sizeof(uint32_t); i++) {
          uint32_t elem = data_manipulator[i];
          data_pointer[i] = ((elem & 0xFFFFFF00) >> 8) | ((elem & 0x000000FF) << 24);
        }
        break;

      default:
        for (uint32_t i = 0; i < many_bytes / sizeof(uint32_t); i++) {
          uint32_t elem = data_manipulator[i];
          data_pointer[i] = 
            ((elem & 0xFF000000) >> 24) |
            ((elem & 0x00FF0000) >> 8) |
            ((elem & 0x0000FF00) << 8) |
            ((elem & 0x000000FF) << 24);
        }
        break;
    };
    vkUnmapMemory(device, memdev);
  }
}
