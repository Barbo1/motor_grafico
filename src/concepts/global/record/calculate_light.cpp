#include "../../../../headers/concepts/global.hpp"
#include "../../../../headers/concepts/lights.hpp"

#include <cstdint>
#include <span>
#include <span>
#include <vulkan/vulkan_core.h>

void Global::calculate_light (
  Arena& arena,
  DynamicalArena& darena,
  std::span<std::pair<Light, MaskObjectList>, std::dynamic_extent> segments,
  int* error
) {

  ArenaConstexFlag context = arena.get_context();

  std::size_t many_lines = 0;
  std::size_t many_lights = std::min(segments.size(), MAX_LIGHT_SOURCES);

  MemDir2* lines = arena.atalloc<MemDir2>(2 * MAX_LIGHT_SEGMENTS);
  uint32_t* indeces = arena.atalloc<uint32_t>(MAX_LIGHT_SEGMENTS);
  GroupLight* groups = arena.atalloc<GroupLight>(many_lights);
  const Dir2 screen_dims (
    this->swap_chain_info.decided_extent.width, 
    this->swap_chain_info.decided_extent.height
  );

  // ---------------------------------------------------
  // ·  filling lights information inside the buffers  ·
  // ---------------------------------------------------

  for (uint32_t ss = 0; ss < many_lights; ss++) {
    if (MAX_LIGHT_SEGMENTS <= many_lines)
      break;

    Light& light = segments[ss].first;
    MaskObjectList& parts = segments[ss].second;
    const Dir2 light_pos (light.position);

    // filter lines over the physical bound.
    MaskObjectList filtered = filter_segments_point_view (darena, parts, light, screen_dims);
    if (filtered.size == 0) 
      continue;

    // filter lines over the focal bound(if needed).
    if (light.type == LightType::LT_FOCALIZED) {
      MaskObjectList aux = filter_segments_focal_view (darena, filtered, light);
      darena.complete_free_mo (filtered.obj);
      if (aux.size == 0) 
        continue;
      filtered = aux;
    }

    // find the covering view.
    MaskObjectList viewed = generate_view_covering (
      arena,
      darena,
      filtered, 
      light_pos, 
      ViewGeneration::VG_POINT
    );
    darena.complete_free_mo (filtered.obj);
    if (viewed.size == 0)
      continue;

    // reposition lines.
    uint32_t top = std::min(viewed.size, MAX_LIGHT_SEGMENTS - many_lines);
    auto iter = viewed.obj; 
    for (uint32_t i = many_lines; i < top + many_lines; i++) {
      Dir2 v1 = Dir2(iter->point1).msub(2.f, screen_dims).dir_div(screen_dims);
      Dir2 v2 = Dir2(iter->point2).msub(2.f, screen_dims).dir_div(screen_dims);

      uint32_t line_index = 2 * i;
      lines[line_index].store(v1);
      lines[line_index + 1].store(v2);
      indeces[i] = ss;

      iter = iter->next;
    }

    // changing information if there are lines.
    many_lines += top;
    GroupLight light_info = GroupLight {
      .focal_line {},
      .color = light.color,
      .position = light.position,
      .position_normalized = MemDir2(),
      .intensity = light.intensity,
      .attenuation = light.attenuation,
      .type = light.type
    };
    light_info.position_normalized.store(light_pos.msub(2.f, screen_dims).dir_div(screen_dims));
    light_info.focal_line[0].store(Dir2(light.focal_line[0]).msub(2.f, screen_dims).dir_div(screen_dims));
    light_info.focal_line[1].store(Dir2(light.focal_line[1]).msub(2.f, screen_dims).dir_div(screen_dims));
    groups[ss] = light_info;

    darena.complete_free_mo (viewed.obj);
  }


  // ----------------------------------------------
  // ·  filling gpu buffers with the information  ·
  // ----------------------------------------------

  vulkan_charge_buffer (
    this->device, 
    this->memdev, 
    this->light_state.light_lines, 
    lines,
    many_lines * 2 * sizeof(MemDir2),
    error
  );
  if (*error < 0) { *error = -1; return; }

  vulkan_charge_buffer (
    this->device, 
    this->memdev, 
    this->light_state.light_indeces, 
    indeces, 
    many_lines * sizeof(uint32_t),
    error
  );
  if (*error < 0) { *error = -2; return; }

  vulkan_charge_buffer (
    this->device, 
    this->memdev, 
    this->light_state.light_groups, 
    groups, 
    many_lights * sizeof(GroupLight),
    error
  );
  if (*error < 0) { *error = -3; return; }

  arena.go_back_context(context);


  // ---------------------
  // ·  begin rendering  ·
  // ---------------------

  VkCommandBuffer& comm_buff = this->command_buffers[this->current_command_buffer].command_buffer;
  VkDescriptorSet& descriptor = this->descriptors[1];
  VSPipelineState& pipeline = this->pipeline[1];
  ImageGPU& shadow_image = this->light_state.shadow_images[this->current_image];

  VkRenderingAttachmentInfo render_att_info = {
    .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
    .pNext = nullptr,
    .imageView = shadow_image.extension->view,
    .imageLayout = VK_IMAGE_LAYOUT_GENERAL,
    .resolveMode = VK_RESOLVE_MODE_NONE,
    .resolveImageView = VK_NULL_HANDLE,
    .resolveImageLayout = VK_IMAGE_LAYOUT_GENERAL,
    .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
    .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
    .clearValue = { .color = this->light_state.color }
  };
  VkRenderingInfo render_info {
    .sType = VK_STRUCTURE_TYPE_RENDERING_INFO,
    .pNext = nullptr,
    .flags = 0,
    .renderArea = {
      .offset = { 0, 0 }, 
      .extent = swap_chain_info.decided_extent
    },
    .layerCount = 1,
    .viewMask = 0,
    .colorAttachmentCount = 1,
    .pColorAttachments = &render_att_info,
    .pDepthAttachment = VK_NULL_HANDLE,
    .pStencilAttachment = VK_NULL_HANDLE
  };

  vkCmdBeginRendering(comm_buff, &render_info);

  // ------------------
  // ·  print images  ·
  // ------------------

  VkDescriptorBufferInfo info_buffers_bind[3] {
    { .buffer = this->light_state.light_lines.data, .offset = 0, .range = many_lines * 2 * sizeof(MemDir2) }, 
    { .buffer = this->light_state.light_indeces.data, .offset = 0, .range = many_lines * sizeof(uint32_t) }, 
    { .buffer = this->light_state.light_groups.data, .offset = 0, .range = many_lights * sizeof(GroupLight) },
  };

  VkWriteDescriptorSet write[3] {
    {
      .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
      .pNext = nullptr,
      .dstSet = descriptor,
      .dstBinding = 0,
      .dstArrayElement = 0,
      .descriptorCount = 1,
      .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
      .pImageInfo = nullptr,
      .pBufferInfo = info_buffers_bind,
      .pTexelBufferView = nullptr
    }, {
      .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
      .pNext = nullptr,
      .dstSet = descriptor,
      .dstBinding = 1,
      .dstArrayElement = 0,
      .descriptorCount = 1,
      .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
      .pImageInfo = nullptr,
      .pBufferInfo = info_buffers_bind + 1,
      .pTexelBufferView = nullptr
    }, {
      .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
      .pNext = nullptr,
      .dstSet = descriptor,
      .dstBinding = 2,
      .dstArrayElement = 0,
      .descriptorCount = 1,
      .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
      .pImageInfo = nullptr,
      .pBufferInfo = info_buffers_bind + 2,
      .pTexelBufferView = nullptr
    }
  };

  vkUpdateDescriptorSets(device, 3, write, 0, nullptr);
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
  vkCmdDraw(comm_buff, 2 * many_lines, 1, 0, 0);

  vkCmdEndRendering(comm_buff);


  // --------------------
  // ·  memory barrier  ·
  // --------------------

  VkImageMemoryBarrier2 barrier_info {
    .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
    .pNext = nullptr,
    .srcStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT,
    .srcAccessMask = VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT,
    .dstStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT,
    .dstAccessMask = VK_ACCESS_2_SHADER_STORAGE_READ_BIT,
    .oldLayout = VK_IMAGE_LAYOUT_GENERAL,
    .newLayout =  VK_IMAGE_LAYOUT_GENERAL,
    .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
    .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
    .image = shadow_image.image,
    .subresourceRange = VkImageSubresourceRange {
      .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
      .baseMipLevel = 0,
      .levelCount = 1,
      .baseArrayLayer = 0,
      .layerCount = 1
    }
  };

  VkDependencyInfo dep_info {
    .sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
    .pNext = nullptr,
    .dependencyFlags = VK_DEPENDENCY_BY_REGION_BIT,
    .memoryBarrierCount = 0,
    .pMemoryBarriers = nullptr,
    .bufferMemoryBarrierCount = 0,
    .pBufferMemoryBarriers = nullptr,
    .imageMemoryBarrierCount = 1,
    .pImageMemoryBarriers = &barrier_info
  };

  vkCmdPipelineBarrier2(comm_buff, &dep_info);
}
