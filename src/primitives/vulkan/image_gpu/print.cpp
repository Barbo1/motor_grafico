#include "../../../../headers/primitives/vulkan.hpp"

void vulkan_print_image (
  const VkImage& src_image,
  const VkImage& dst_image,
  VkCommandBuffer& command_buffer,
  Dir2 position,
  Dir2 image_dimention,
  Dir2 print_dimention
) {

  Dir2 offset = Dir2 (
    std::min(image_dimention.x(), print_dimention.x()),
    std::min(image_dimention.y(), print_dimention.y())
  );
  Dir2 cond = position + offset;
  if (cond.x() <= 0.f || cond.y() <= 0.f) return;

  Dir2 pos_off = position - offset;
  Dir2 dev = -pos_off.min0();

  pos_off += dev;
  Dir2 dim_off = image_dimention - offset + dev;
  Dir2 off_2 = offset.msub(2.f, dev);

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
      .x = static_cast<int32_t>(dim_off.x()), 
      .y = static_cast<int32_t>(dim_off.y()), 
      .z = 0
    },
    .dstSubresource = VkImageSubresourceLayers {
      .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
      .mipLevel = 0,
      .baseArrayLayer = 0,
      .layerCount = 1
    },
    .dstOffset = VkOffset3D { 
      .x = static_cast<int32_t>(pos_off.x()), 
      .y = static_cast<int32_t>(pos_off.y()), 
      .z = 0 
    },
    .extent = VkExtent3D { 
      .width = static_cast<uint32_t>(off_2.x()), 
      .height = static_cast<uint32_t>(off_2.y()), 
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
