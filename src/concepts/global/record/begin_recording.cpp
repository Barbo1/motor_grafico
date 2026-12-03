#include "../../../../headers/concepts/global.hpp"

void Global::begin_recording () {
  this->ext_samplers.clear();
  this->ext_images_info.clear();
  this->image_index_mapping.clear();

  VkCommandBuffer& comm_buff = this->command_buffers[this->current_command_buffer].command_buffer;
  vkCmdBeginRendering(comm_buff, this->render_info);
}
