#include "../../../../headers/primitives/vulkan.hpp"
#include <vulkan/vulkan_core.h>

void vulkan_create_logical_device(
  // in.
  VkPhysicalDevice& physical_device, 
  uint32_t qfamily,

  // out.
  VkDevice& device, 
  int* error
) {
  float priority = 1.0f;
  VkDeviceQueueCreateInfo queue_info {
    .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .queueFamilyIndex = qfamily,
    .queueCount = 1,
    .pQueuePriorities = &priority,
  };

  VkPhysicalDeviceVulkan13Features vk13feat{};
  vk13feat.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;

  VkPhysicalDeviceVulkan12Features vk12feat{};
  vk12feat.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES;
  vk12feat.pNext = &vk13feat;

  VkPhysicalDeviceFeatures2 features2 {};
  features2.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
  features2.pNext = &vk12feat;

  vkGetPhysicalDeviceFeatures2(physical_device, &features2);

  if (!vk12feat.shaderSampledImageArrayNonUniformIndexing) {
    *error = -1;
    return;
  }

  if (!vk13feat.dynamicRendering) {
    *error = -2;
    return;
  }

  if (!features2.features.geometryShader) {
    *error = -3;
    return;
  }

  if (!features2.features.logicOp) {
    *error = -4;
    return;
  }

  VkPhysicalDeviceDynamicRenderingFeatures dyname_rend{};
  dyname_rend.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_FEATURES;
  dyname_rend.pNext = nullptr;
  dyname_rend.dynamicRendering = VK_TRUE;

  vk12feat.pNext = &dyname_rend;

  VkPhysicalDeviceFeatures device_features = {};
  device_features.geometryShader = VK_TRUE;
  device_features.logicOp = VK_TRUE;

  const char* device_extensions[] = {VK_KHR_SWAPCHAIN_EXTENSION_NAME};

  VkDeviceCreateInfo device_info = {
    .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
    .pNext = &vk12feat,
    .flags = 0,
    .queueCreateInfoCount = 1,
    .pQueueCreateInfos = &queue_info,
    .enabledLayerCount = 0,
    .ppEnabledLayerNames = nullptr,
    .enabledExtensionCount = 1,
    .ppEnabledExtensionNames = device_extensions,
    .pEnabledFeatures = &device_features, 
  };

  if (vkCreateDevice(physical_device, &device_info, nullptr, &device) != VK_SUCCESS) {
    *error = -5;
  } else {
    *error = 0;
  }
}
