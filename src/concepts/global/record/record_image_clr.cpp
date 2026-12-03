#include "../../../../headers/concepts/global.hpp"
#include <SDL2/SDL_render.h>
#include <vulkan/vulkan_core.h>

void Global::record_image_clr (const ImageGPU& image, SDL_Color color) {
  VkImageSubresourceRange range {
    .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
    .baseMipLevel = 0,
    .levelCount = 1,
    .baseArrayLayer = 0,
    .layerCount = 1
  };

  VkClearColorValue clear_color {
    .float32 = {
      color.r / 255.f,
      color.g / 255.f,
      color.b / 255.f,
      color.a / 255.f
    }
  };

  vkCmdClearColorImage (
    this->command_buffers[this->current_command_buffer].command_buffer,
    image.image,
    VK_IMAGE_LAYOUT_GENERAL,
    &clear_color,
    1,
    &range
  );
}
