#include "../../../../headers/primitives/vulkan.hpp"

#include <algorithm>
#include <cstdint>
#include <vulkan/vulkan_core.h>

void vulkan_create_swapchain(
  // in.
  VkPhysicalDevice& physical_device, 
  VkDevice& device, 
  VkSurfaceKHR& surface, 
  SDL_Window* window,
  uint32_t waited_frames,

  // out.
  swapChainInfo& swap_chain_info,
  int* error
) {
 
  // searching for format.
  uint32_t many_formats = 0;
  if (vkGetPhysicalDeviceSurfaceFormatsKHR(physical_device, surface, &many_formats, nullptr) != VK_SUCCESS) {
    *error = -1;
    return;
  }

  // searching format.
  VkFormat possible_formats[4] = {
    VK_FORMAT_B8G8R8A8_SRGB,
    VK_FORMAT_R8G8B8A8_SRGB,
    VK_FORMAT_B8G8R8A8_UNORM,
    VK_FORMAT_R8G8B8A8_UNORM
  };

  VkSurfaceFormatKHR* formats = new VkSurfaceFormatKHR[many_formats];
  vkGetPhysicalDeviceSurfaceFormatsKHR(physical_device, surface, &many_formats, formats);
  uint32_t i = 0;
  for (; i < many_formats; i++) {
    bool aux = false;
    for (uint32_t j = 0; j < 4; j++)
      aux |= formats[i].format == possible_formats[j];
    if (aux && formats[i].colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
      break;
  }
  VkColorSpaceKHR color_space;
  if (i == many_formats) {
    *error = -2;
    return;
  } else {
    swap_chain_info.decided_format = formats[i].format;
    color_space = formats[i].colorSpace;
    delete [] formats;
  }

  // searching for present mode.
  uint32_t many_modes = 0;
  if (vkGetPhysicalDeviceSurfacePresentModesKHR(physical_device, surface, &many_modes, nullptr) != VK_SUCCESS) {
    *error = -3;
    return;
  }
  VkPresentModeKHR* modes = new VkPresentModeKHR[many_modes];
  vkGetPhysicalDeviceSurfacePresentModesKHR(
    physical_device,
    surface,
    &many_modes,
    modes 
  );
  uint32_t j = 0;
  for (; j < many_modes; j++) {
    if (modes[j] != VK_PRESENT_MODE_MAILBOX_KHR) {
      break;
    }
  }
  VkPresentModeKHR selected_mode = j == many_modes ? VK_PRESENT_MODE_FIFO_KHR : modes[j];
  delete [] modes;

  // searching for capabilities.
  VkSurfaceCapabilitiesKHR capabilities;
  if (vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physical_device, surface, &capabilities) != VK_SUCCESS) {
    *error = -5;
    return;
  }

  // finding extent.
  VkExtent2D extent;
  if (capabilities.currentExtent.width != 0xFFFFFFFF) {
    extent = capabilities.currentExtent;
  } else {
    int width, height;
    SDL_Vulkan_GetDrawableSize(window, &width, &height);
    extent = VkExtent2D {
      .width = std::clamp(
        static_cast<uint32_t>(width), 
        capabilities.minImageExtent.width, 
        capabilities.maxImageExtent.width
      ),
      .height = std::clamp(
        static_cast<uint32_t>(height), 
        capabilities.minImageExtent.height, 
        capabilities.maxImageExtent.height
      )
    };
  }

  swap_chain_info.decided_extent = extent;

  // seting how many frames will be create for the swapchain. 
  swap_chain_info.many_images = std::clamp(
    waited_frames, 
    capabilities.minImageCount, 
    (capabilities.maxImageCount != 0 ? capabilities.maxImageCount: 0xFFFFFFFF)
  );

  // creating swapchain. 
  VkSwapchainCreateInfoKHR swap_chain_create_info {
    .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
    .pNext = nullptr,
    .flags = 0,
    .surface = surface,
    .minImageCount = swap_chain_info.many_images,
    .imageFormat = swap_chain_info.decided_format,
    .imageColorSpace = color_space,
    .imageExtent = extent,
    .imageArrayLayers = 1,
    .imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
    .imageSharingMode = VK_SHARING_MODE_EXCLUSIVE,
    .queueFamilyIndexCount = 0,
    .pQueueFamilyIndices = nullptr,
    .preTransform = capabilities.currentTransform,
    .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
    .presentMode = selected_mode,
    .clipped = VK_TRUE,
    .oldSwapchain = VK_NULL_HANDLE
  };
  if (vkCreateSwapchainKHR(device, &swap_chain_create_info, nullptr, &swap_chain_info.swap_chain) != VK_SUCCESS) {
    *error = -6;
    return;
  }

  // creating image views.
  swap_chain_info.swap_chain_image = new VkImage[swap_chain_info.many_images];
  vkGetSwapchainImagesKHR(
    device,
    swap_chain_info.swap_chain,
    &swap_chain_info.many_images,
    swap_chain_info.swap_chain_image
  );

  swap_chain_info.swap_chain_image_views = new VkImageView[swap_chain_info.many_images];
  swap_chain_info.swap_chain_image_sampler = new VkSampler[swap_chain_info.many_images];
  for (uint32_t i = 0; i < swap_chain_info.many_images; i++) {
    VkImageViewCreateInfo image_view_info {
      .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
      .pNext = nullptr,
      .flags = 0,
      .image = swap_chain_info.swap_chain_image[i],
      .viewType = VK_IMAGE_VIEW_TYPE_2D,
      .format = swap_chain_info.decided_format,
      .components = {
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
        .layerCount = 1,
      }
    };

    if (vkCreateImageView(device, &image_view_info, nullptr, &swap_chain_info.swap_chain_image_views[i]) != VK_SUCCESS) {
      *error = -7;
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
  
    vkCreateSampler(device, &info_sampler, nullptr, &swap_chain_info.swap_chain_image_sampler[i]);
    if (*error < 0) {
      *error = -8;
      return;
    }
  }

  *error = 0;
}
