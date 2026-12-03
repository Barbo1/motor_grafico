#include "../../../../headers/concepts/global.hpp"
#include <SDL2/SDL_render.h>
#include <vulkan/vulkan_core.h>

void Global::record_rectangle (Dir2 position, Dir2 dimention, SDL_Color color) {
  Dir2 aux = position - dimention;
  Dir2 vec_init = aux.max0();
  Dir2 vec_dims = dimention.madd(2.f, aux.min0());

  if (vec_dims.x() <= 0.f || vec_dims.y() <= 0) return;
  VkClearRect clear_rect{
    .rect = {
      .offset = {static_cast<int>(vec_init.x()), static_cast<int>(vec_init.y())},
      .extent = {static_cast<uint32_t>(vec_dims.x()), static_cast<uint32_t>(vec_dims.y())}
    },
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

  VkClearAttachment info_clear_att {
    .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
    .colorAttachment = 0,
    .clearValue = {
      .color = clear_color
    }
  };

  vkCmdClearAttachments(
    this->command_buffers[this->current_command_buffer].command_buffer,
    1,
    &info_clear_att,
    1,
    &clear_rect
  );
}
