#include "../../../../headers/concepts/global.hpp"

void Global::begin (int* error, ImageGPU* image, SDL_Color* color) {
  this->c_print_image = nullptr;
  VkCommandBuffer& comm_buff = this->command_buffers[this->current_command_buffer].command_buffer;
  VkFence& curr_fence = this->command_buffers[this->current_command_buffer].fence;
    
  vkWaitForFences(device, 1, &curr_fence, VK_TRUE, UINT64_MAX);
  vkResetFences(device, 1, &curr_fence);

  if (image != nullptr) {
    this->c_print_image = image;
    if (image->extension == nullptr) {
      vulkan_extend_images(this->device, *image, this->swap_chain_info, error);
      if (*error < 0) { *error = -1; return; }
    }

    this->render_att_info->imageView = image->extension->view;
    if (color != nullptr) {
      this->render_att_info->loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
      this->render_att_info->clearValue = {
        VkClearColorValue {
          .float32 = {
            color->r / 255.f, 
            color->b / 255.f, 
            color->g / 255.f, 
            color->a / 255.f
          }
        }
      };
    } else {
      this->render_att_info->loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    }
  } else {
    while (true) {
      VkResult res = vkAcquireNextImageKHR(
        device, 
        swap_chain_info.swap_chain, 
        UINT64_MAX, 
        present_semaphore, 
        VK_NULL_HANDLE, 
        &this->current_image
      );
      switch (res) {
        case VK_NOT_READY:
          this->current_image = (this->current_image + 1) % this->swap_chain_info.many_images;
          continue;
        case VK_SUCCESS:
        case VK_SUBOPTIMAL_KHR:
          goto IMAGE_FINDED;
        default:
          *error = -1;
          return;
      }
    }
    IMAGE_FINDED:
    
    this->render_att_info->loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    this->render_att_info->clearValue = {
      VkClearColorValue {
        .float32 = {
          this->c_bg_color.r / 255.f, 
          this->c_bg_color.b / 255.f, 
          this->c_bg_color.g / 255.f, 
          this->c_bg_color.a / 255.f
        }
      }
    };
    this->render_att_info->imageView = swap_chain_info.swap_chain_image_views[this->current_image];
  }

  if (vkResetCommandBuffer(comm_buff, 0) != VK_SUCCESS) {
    *error = -2;
    return;
  }

  VkCommandBufferBeginInfo comm_begin_info {
    .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
    .pNext = nullptr,
    .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT ,
    .pInheritanceInfo = nullptr
  };
  if (vkBeginCommandBuffer(comm_buff, &comm_begin_info) != VK_SUCCESS) {
    *error = -3;
    return;
  }
}
