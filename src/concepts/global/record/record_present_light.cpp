#include "../../../../headers/concepts/global.hpp"

void Global::record_present_light () {
  VkCommandBuffer& comm_buff = this->command_buffers[current_command_buffer].command_buffer;
  VSPipelineState& pipeline = this->pipeline[2];
  VkDescriptorSet& descriptor = this->descriptors[2];

  ImageGPU& src = this->light_state.shadow_images[this->current_image];
  VkDescriptorImageInfo images_info[2] {
    {
      .sampler = src.extension->sampler,
      .imageView = src.extension->view,
      .imageLayout = VK_IMAGE_LAYOUT_GENERAL
    }, {
      .sampler = this->swap_chain_info.swap_chain_image_sampler[this->current_image],
      .imageView = this->swap_chain_info.swap_chain_image_views[this->current_image],
      .imageLayout = VK_IMAGE_LAYOUT_GENERAL
    }
  };

  VkWriteDescriptorSet write {
    .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
    .pNext = nullptr,
    .dstSet = descriptor,
    .dstBinding = 0,
    .dstArrayElement = 0,
    .descriptorCount = 2,
    .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
    .pImageInfo = images_info,
    .pBufferInfo = nullptr,
    .pTexelBufferView = nullptr
  };
  
  vkUpdateDescriptorSets(device, 1, &write, 0, nullptr);
  vkCmdBindDescriptorSets(
    comm_buff, 
    VK_PIPELINE_BIND_POINT_GRAPHICS, 
    pipeline.pipeline_layout, 
    0, 1, &descriptor,
    0, nullptr
  );
  vkCmdBindPipeline(comm_buff, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline.pipeline);
  vkCmdSetViewport(comm_buff, 0, 1, &pipeline.viewport);
  vkCmdSetScissor(comm_buff, 0, 1, &pipeline.scissor);
  vkCmdDraw(comm_buff, 6, 1, 0, 0);
}
