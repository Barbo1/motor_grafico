#include "../../../../headers/primitives/vulkan.hpp"

int32_t vulkan_deduce_physical_memory_properties_index(VkPhysicalDevice &device, VkMemoryPropertyFlags props) {
  VkPhysicalDeviceMemoryProperties properties;
  vkGetPhysicalDeviceMemoryProperties(device, &properties);
  
  for (int32_t i = 0; i < static_cast<int32_t>(properties.memoryTypeCount); i++) {
    if ((properties.memoryTypes[i].propertyFlags & props) == props) {
      return i;
    }
  }

  return -1;
}
