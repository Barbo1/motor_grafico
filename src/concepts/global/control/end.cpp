#include "../../../../headers/concepts/global.hpp"

void Global::end (int* error) {
  VkCommandBuffer& comm_buff = this->command_buffers[this->current_command_buffer].command_buffer;
  VkFence& curr_fence = this->command_buffers[this->current_command_buffer].fence;

  // end recording.
  if (vkEndCommandBuffer(comm_buff) != VK_SUCCESS) {
    *error = -1;
    return;
  }

  // submiting over an image.
  if (this->c_print_image != nullptr) {

    VkSubmitInfo submit_info {
      .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
      .pNext = nullptr,
      .waitSemaphoreCount = 0,
      .pWaitSemaphores = nullptr,
      .pWaitDstStageMask = nullptr,
      .commandBufferCount = 1,
      .pCommandBuffers = &comm_buff,
      .signalSemaphoreCount = 0,
      .pSignalSemaphores = nullptr
    };
    if (vkQueueSubmit (this->Qgraphic, 1, &submit_info, curr_fence) != VK_SUCCESS) {
      *error = -2;
      return;
    }

  // submiting over the screen.
  } else {

    VkPipelineStageFlags wait_flags = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    VkSubmitInfo submit_info {
      .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
      .pNext = nullptr,
      .waitSemaphoreCount = 1,
      .pWaitSemaphores = &this->present_semaphore,
      .pWaitDstStageMask = &wait_flags,
      .commandBufferCount = 1,
      .pCommandBuffers = &comm_buff,
      .signalSemaphoreCount = 1,
      .pSignalSemaphores = this->submit_semaphores + this->current_image
    };
    if (vkQueueSubmit (this->Qgraphic, 1, &submit_info, curr_fence) != VK_SUCCESS) {
      *error = -2;
      return;
    }

    VkPresentInfoKHR present_info {
      .sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
      .pNext = nullptr,
      .waitSemaphoreCount = 1,
      .pWaitSemaphores = this->submit_semaphores + this->current_image,
      .swapchainCount = 1,
      .pSwapchains = &this->swap_chain_info.swap_chain,
      .pImageIndices = &this->current_image,
      .pResults = nullptr
    };
    if (vkQueuePresentKHR (this->Qgraphic, &present_info) != VK_SUCCESS) {
      *error = -3;
      return;
    }
    
    this->current_command_buffer = (this->current_command_buffer + 1) % this->command_buffers.size();
    this->current_image = (this->current_image + 1) % this->swap_chain_info.many_images;
  }
}
