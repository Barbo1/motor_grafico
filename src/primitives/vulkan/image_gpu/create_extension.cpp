#include "../../../../headers/primitives/vulkan.hpp"

void vulkan_extend_images (
  VkDevice& device, 
  ImageGPU& image, 
  swapChainInfo& swap_chain_info,
  int* error
) {

  image.extension = new ImageExtension;

  VkImageViewCreateInfo info_view {
    .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .image = image.image,
    .viewType = VK_IMAGE_VIEW_TYPE_2D,
    .format = swap_chain_info.decided_format,
    .components {
      .r = VK_COMPONENT_SWIZZLE_IDENTITY,
      .g = VK_COMPONENT_SWIZZLE_IDENTITY,
      .b = VK_COMPONENT_SWIZZLE_IDENTITY,
      .a = VK_COMPONENT_SWIZZLE_IDENTITY
    },
    .subresourceRange {
      .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
      .baseMipLevel = 0,
      .levelCount = 1,
      .baseArrayLayer = 0,
      .layerCount = 1
    }
  };

  if (vkCreateImageView(device, &info_view, nullptr, &image.extension->view) != VK_SUCCESS) {
    *error = -1;
    return;
  }

  VkSamplerCreateInfo info_sampler {
    .sType =  VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .magFilter = VK_FILTER_NEAREST,
    .minFilter = VK_FILTER_NEAREST,
    .mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST,
    .addressModeU = VK_SAMPLER_ADDRESS_MODE_REPEAT,
    .addressModeV = VK_SAMPLER_ADDRESS_MODE_REPEAT,
    .addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT,
    .mipLodBias = 0.f,
    .anisotropyEnable = VK_FALSE,
    .maxAnisotropy = 0.f,
    .compareEnable = VK_FALSE,
    .compareOp = VK_COMPARE_OP_NEVER,
    .minLod = 0.f,
    .maxLod = 0.f,
    .borderColor = VK_BORDER_COLOR_INT_TRANSPARENT_BLACK,
    .unnormalizedCoordinates = VK_FALSE
  };

  ;
  if (vkCreateSampler(device, &info_sampler, nullptr, &image.extension->sampler) != VK_SUCCESS) {
    *error = -2;
  } else {
    *error = 0;
  }
}
