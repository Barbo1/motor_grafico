#include "../../../../headers/primitives/vulkan.hpp"

void vulkan_create_device_memory (
  // in.
  VkDevice& device,
  VkPhysicalDevice& physical_device, 

  // out.
  VkDeviceMemory& memdev,
  int* error
) {
  int32_t pdmp_index = vulkan_deduce_physical_memory_properties_index(
    physical_device, 
    VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
  );
  if (pdmp_index < 0) { *error = -1; return; }

  VkMemoryAllocateInfo memdev_alloc_info{
    .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
    .pNext = nullptr,
    .allocationSize = MEMORY_IN_DEVICE,
    .memoryTypeIndex = static_cast<uint32_t>(pdmp_index),
  };

  if (vkAllocateMemory(device, &memdev_alloc_info, nullptr, &memdev) != VK_SUCCESS) {
    *error = -2;
  } else {
    *error = 0;
  }
}
