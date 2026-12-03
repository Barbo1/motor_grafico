#include "../../../../headers/concepts/global.hpp"

void Global::end_recording() {
  VkCommandBuffer& comm_buff = this->command_buffers[this->current_command_buffer].command_buffer;
  vkCmdEndRendering(comm_buff);
}
