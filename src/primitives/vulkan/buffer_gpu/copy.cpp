#include "../../../../headers/primitives/vulkan.hpp"

void vulkan_copy_buffer (
  VkDevice& device, 
  VkQueue& Qcompute,
  VSCommandFence& command_buffer,
  BufferGPU& src,
  BufferGPU& dst,
  std::size_t size, 
  std::size_t offset_src,
  std::size_t offset_dst,
  int* error
) {

  if (size < offset_src + src.size || size < offset_dst + dst.size) {
    *error = -1;
    return;
  }
  
  // semaphores information buffers.
  uint64_t waiting_for[2];
  uint64_t signaling_for[2];
  waiting_for[0] = src.semaphore.timeline;
  waiting_for[1] = dst.semaphore.timeline;
  signaling_for[0] = src.semaphore.timeline + 1;
  signaling_for[1] = dst.semaphore.timeline + 1;
  src.semaphore.timeline++;
  dst.semaphore.timeline++;
  VkPipelineStageFlags wait_flags[2] {
    VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
    VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT
  };
  VkSemaphore semaphores[2] {
    src.semaphore.semaphore,
    dst.semaphore.semaphore
  };

  VkFence& fence = command_buffer.fence;
  vkWaitForFences(device, 1, &fence, VK_TRUE, UINT64_MAX);
  vkResetFences(device, 1, &fence);

  // showing sequence.
  VkCommandBufferBeginInfo begin_info {
    .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
    .pNext = nullptr,
    .flags = VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT,
    .pInheritanceInfo = nullptr
  };

  if (vkBeginCommandBuffer(command_buffer.command_buffer, &begin_info) != VK_SUCCESS) {
    *error = -2;
  } else {

    VkBufferCopy2 bcinfo {
      .sType =  VK_STRUCTURE_TYPE_BUFFER_COPY_2,
      .pNext = nullptr,
      .srcOffset = offset_src,
      .dstOffset = offset_dst,
      .size = size
    };
    VkCopyBufferInfo2 copy_info {
      .sType = VK_STRUCTURE_TYPE_COPY_BUFFER_INFO_2,
      .pNext = nullptr,
      .srcBuffer = src.data,
      .dstBuffer = dst.data,
      .regionCount = 1,
      .pRegions = &bcinfo
    };

    vkCmdCopyBuffer2 (command_buffer.command_buffer, &copy_info);
    
    if (vkEndCommandBuffer(command_buffer.command_buffer) != VK_SUCCESS) {
      *error = -3;
    } else {
      VkTimelineSemaphoreSubmitInfo timeline_info {
        .sType = VK_STRUCTURE_TYPE_TIMELINE_SEMAPHORE_SUBMIT_INFO,
        .pNext = nullptr,
        .waitSemaphoreValueCount = 2,
        .pWaitSemaphoreValues = waiting_for,
        .signalSemaphoreValueCount = 2,
        .pSignalSemaphoreValues = signaling_for
      };
      VkSubmitInfo submit_info {
        .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
        .pNext = &timeline_info,
        .waitSemaphoreCount = 2,
        .pWaitSemaphores = semaphores,
        .pWaitDstStageMask = wait_flags,
        .commandBufferCount = 1,
        .pCommandBuffers = &command_buffer.command_buffer,
        .signalSemaphoreCount = 2,
        .pSignalSemaphores = semaphores
      };

      if (vkQueueSubmit(Qcompute, 1, &submit_info, fence) != VK_SUCCESS) {
        *error = -4;
      } else {
        *error = 0;
      }
    }
  }
}
