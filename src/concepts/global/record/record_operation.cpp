#include "../../../../headers/concepts/global.hpp"

void Global::record_operation (
  uint32_t pipeline_index,
  uint32_t descriptor_index,
  uint32_t workload,
  const std::vector<VkDescriptorBufferInfo>& info_buffers_bind
) {
  
  VkCommandBuffer& comm_buff = this->command_buffers[current_command_buffer].command_buffer;
  VkDescriptorSet& descriptor = this->descriptors[descriptor_index];
  VSPipelineState& pipeline = this->pipeline[pipeline_index];

  std::vector<VkWriteDescriptorSet> write(info_buffers_bind.size());
  for (uint32_t i = 0; i < info_buffers_bind.size(); i++) {
    write.push_back({
      .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
      .pNext = nullptr,
      .dstSet = descriptor,
      .dstBinding = i,
      .dstArrayElement = 0,
      .descriptorCount = 1,
      .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
      .pImageInfo = nullptr,
      .pBufferInfo = info_buffers_bind.data() + i,
      .pTexelBufferView = nullptr
    });
  }

  vkUpdateDescriptorSets(device, write.size(), write.data(), 0, nullptr);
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
  vkCmdDraw(comm_buff, workload, 1, 0, 0);
}
