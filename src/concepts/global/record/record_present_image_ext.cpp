#include "../../../../headers/concepts/global.hpp"

void Global::record_present_image_ext (int* error) {
  VkCommandBuffer& comm_buff = this->command_buffers[this->current_command_buffer].command_buffer;
  VSPipelineState& pipeline = this->pipeline[0];
  VkDescriptorSet& descriptor = this->descriptors[0];

  uint32_t many_samplers = std::min(this->ext_samplers.size(), MAX_PIPELINE_IMAGES_SAMPLERS);
  uint32_t many_boxes = std::min(this->ext_images_info.size(), MAX_PIPELINE_IMAGES_BOXES);
  
  if (many_boxes == 0 || many_samplers == 0) { 
    *error = 1; 
    return;
  } else {
    *error = 0;
  }

  vulkan_charge_buffer (
    this->device, 
    this->memdev, 
    this->ext_images_info_buffer, 
    (void*)this->ext_images_info.data(), 
    many_boxes * sizeof(InfoImages), 
    error
  );
  if (*error < 0) { *error = -1; return; }

  VkDescriptorBufferInfo info_buffers_bind { 
    .buffer = this->ext_images_info_buffer.data, 
    .offset = 0, 
    .range = many_boxes * sizeof(InfoImages) 
  };

  VkWriteDescriptorSet write[2] {
    {
      .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
      .pNext = nullptr,
      .dstSet = descriptor,
      .dstBinding = 0,
      .dstArrayElement = 0,
      .descriptorCount = 1,
      .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
      .pImageInfo = nullptr,
      .pBufferInfo = &info_buffers_bind,
      .pTexelBufferView = nullptr
    }, {
      .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
      .pNext = nullptr,
      .dstSet = descriptor,
      .dstBinding = 1,
      .dstArrayElement = 0,
      .descriptorCount = many_samplers,
      .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
      .pImageInfo = this->ext_samplers.data(),
      .pBufferInfo = nullptr,
      .pTexelBufferView = nullptr
    }
  };

  const MemDir2 mid_point (
    this->swap_chain_info.decided_extent.width * 0.5f, 
    this->swap_chain_info.decided_extent.height * 0.5f
  );

  vkUpdateDescriptorSets(this->device, 2, write, 0, nullptr);
  vkCmdBindDescriptorSets(
    comm_buff, 
    VK_PIPELINE_BIND_POINT_GRAPHICS, 
    pipeline.pipeline_layout, 
    0, 1, &descriptor,
    0, nullptr
  );
  vkCmdPushConstants(
    comm_buff,
    pipeline.pipeline_layout,
    VK_SHADER_STAGE_GEOMETRY_BIT,
    0,
    sizeof(MemDir2),
    &mid_point
  );
  vkCmdBindPipeline(comm_buff, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline.pipeline);
  vkCmdSetViewport(comm_buff, 0, 1, &pipeline.viewport);
  vkCmdSetScissor(comm_buff, 0, 1, &pipeline.scissor);
  vkCmdDraw(comm_buff, 2 * many_boxes, 1, 0, 0);
}
