#include "../../../../headers/primitives/vulkan.hpp"

void vulkan_create_physical_device(
  // in.
  VkInstance& vk_instance, 
  std::size_t max_pipeline_images_samplers,
  std::size_t max_pipeline_images_boxes,

  // out.
  VkPhysicalDevice& physical_device, 
  uint32_t& qfamily, 
  int* error
) {
  uint32_t many_devices = 0;
  if (vkEnumeratePhysicalDevices(vk_instance, &many_devices, nullptr) != VK_SUCCESS || many_devices == 0) {
    *error = -1;
    return;
  }

  VkPhysicalDevice* physical_devices = new VkPhysicalDevice[many_devices];
  if (vkEnumeratePhysicalDevices(vk_instance, &many_devices, physical_devices) != VK_SUCCESS) {
    *error = -2;
    return;
  }

  VkPhysicalDeviceProperties2 device_prop {};
  device_prop.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2;
  device_prop.pNext = nullptr;

  int32_t selected_device = -1;
  int32_t selected_family = -1;
  VkPhysicalDeviceType selected_type;
  for (uint32_t i = 0; i < many_devices; i++) {
    vkGetPhysicalDeviceProperties2(physical_devices[i], &device_prop);

    switch (device_prop.properties.deviceType) {
      case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
        if (selected_device >= 0) {
          if (selected_type == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) {
            continue;
          }
        }
      case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:
        if (selected_device >= 0) {
          continue;
        }
      case VK_PHYSICAL_DEVICE_TYPE_CPU:
        if (selected_device >= 0) {
          if (
            selected_type == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU || 
            selected_type == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU
          ) {
            continue;
          }
        }
        break;
      default:
        continue;
    }

    if (device_prop.properties.limits.maxPerStageDescriptorSampledImages < max_pipeline_images_samplers) {
      continue;
    }

    if (device_prop.properties.limits.maxPerStageDescriptorSamplers < max_pipeline_images_samplers + 1) {
      continue;
    }

    if (device_prop.properties.limits.maxPerStageResources < max_pipeline_images_samplers + 2) {
      continue;
    }

    if (device_prop.properties.limits.maxDescriptorSetSamplers < max_pipeline_images_samplers + max_pipeline_images_boxes) {
      continue;
    }

    if (device_prop.properties.limits.maxDescriptorSetSampledImages < max_pipeline_images_samplers) {
      continue;
    }

    uint32_t many_queues = 0, j = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(physical_devices[i], &many_queues, nullptr);
    std::vector<VkQueueFamilyProperties> queues_props = std::vector<VkQueueFamilyProperties>(many_queues);
    vkGetPhysicalDeviceQueueFamilyProperties(physical_devices[i], &many_queues, queues_props.data());

    for (; j < many_queues; j++) {
      VkQueueFlags curr_flags = queues_props[j].queueFlags;
      uint32_t curr_count = queues_props[j].queueCount;
      if ((curr_flags & VK_QUEUE_COMPUTE_BIT) && (curr_flags & VK_QUEUE_GRAPHICS_BIT) && (curr_count > 0)) {
        break;
      }
    } 

    if (j < many_queues) {
      selected_device = i;
      selected_family = j;
      selected_type = device_prop.properties.deviceType;
    }
  }

  if (selected_device < 0) {
    *error = -3;
  } else {
    physical_device = physical_devices[selected_device]; 
    qfamily = selected_family;
    *error = 0;
  }
}
