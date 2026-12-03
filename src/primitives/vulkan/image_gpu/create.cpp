#include "../../../../headers/primitives/vulkan.hpp"

ImageGPU vulkan_create_image (
  VkDevice& device, 
  VkDeviceMemory& memdev, 
  swapChainInfo& swap_chain_info,
  std::size_t height, 
  std::size_t width, 
  std::size_t size,
  std::size_t& actual_offset,
  int* error
) {
  ImageGPU ret_image;

  if (size <= 0) {
    *error = -1;
    return ret_image;
  }

  VkImageCreateInfo info {
    .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .imageType = VK_IMAGE_TYPE_2D,
    .format = swap_chain_info.decided_format,
    .extent {
      .width = static_cast<uint32_t>(width),
      .height = static_cast<uint32_t>(height),
      .depth = 1
    },
    .mipLevels = 1,
    .arrayLayers = 1,
    .samples = VK_SAMPLE_COUNT_1_BIT,
    .tiling = VK_IMAGE_TILING_LINEAR,
    .usage = VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
    .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
    .queueFamilyIndexCount = 0,
    .pQueueFamilyIndices = nullptr,
    .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED
  };

  if (vkCreateImage(device, &info, nullptr, &ret_image.image) != VK_SUCCESS) {
    *error = -2;
    return ret_image;
  }

  VkMemoryRequirements req_info;
  vkGetImageMemoryRequirements (device, ret_image.image, &req_info);
  std::size_t new_size = std::max (req_info.size, size);
  std::size_t new_offset = actual_offset + ((req_info.alignment - 1) & ~(actual_offset - 1));

  if (vkBindImageMemory (device, ret_image.image, memdev, new_offset) != VK_SUCCESS) {
    vkDestroyImage (device, ret_image.image, nullptr);
    *error = -3;
  } else {
    actual_offset = new_offset + new_size;

    ret_image.height = height;
    ret_image.width = width;
    ret_image.size = new_size;
    ret_image.offset = new_offset;
    ret_image.extension = nullptr;

    *error = 0;
  }

  return ret_image;
}
