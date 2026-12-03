#include "../../../../headers/primitives/vulkan.hpp"

void vulkan_copy_image (
  const VkImage& src_image,
  const VkImage& dst_image,
  VkCommandBuffer& command_buffer,
  Dir2 dimention
) {

  if (dimention.x() <= 0.f || dimention.y() <= 0.f) return;

  VkImageCopy2 region {
    .sType = VK_STRUCTURE_TYPE_IMAGE_COPY_2,
    .pNext = nullptr,
    .srcSubresource = VkImageSubresourceLayers {
      .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
      .mipLevel = 0,
      .baseArrayLayer = 0,
      .layerCount = 1
    },
    .srcOffset = VkOffset3D { 
      .x = 0, 
      .y = 0, 
      .z = 0
    },
    .dstSubresource = VkImageSubresourceLayers {
      .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
      .mipLevel = 0,
      .baseArrayLayer = 0,
      .layerCount = 1
    },
    .dstOffset = VkOffset3D { 
      .x = 0, 
      .y = 0, 
      .z = 0 
    },
    .extent = VkExtent3D { 
      .width = static_cast<uint32_t>(dimention.x()), 
      .height = static_cast<uint32_t>(dimention.y()), 
      .depth = 1
    }
  };

  VkCopyImageInfo2 info {
    .sType = VK_STRUCTURE_TYPE_COPY_IMAGE_INFO_2,
    .pNext = nullptr,
    .srcImage = src_image,
    .srcImageLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
    .dstImage = dst_image,
    .dstImageLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
    .regionCount = 1,
    .pRegions = &region
  };

  vkCmdCopyImage2 (command_buffer, &info);
}
