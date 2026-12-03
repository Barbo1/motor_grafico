#include "../../../../headers/primitives/vulkan.hpp"

void vulkan_create_compute_pipeline (
  // in.
  VkDevice& device, 
  std::string shader_name,
  VkDescriptorSetLayout& descriptor_layout,

  // out.
  VkPipeline& pipeline,
  VkPipelineLayout pipeline_layout,
  int* error
) {
  VkPipelineLayoutCreateInfo layout_info {
    .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .setLayoutCount = 1,
    .pSetLayouts = &descriptor_layout,
    .pushConstantRangeCount = 0,
    .pPushConstantRanges = nullptr 
  };

  if (vkCreatePipelineLayout(device, &layout_info, nullptr, &pipeline_layout) != VK_SUCCESS) {
    *error = -1;
    return;
  }
  
  VkShaderModule mod = charge_module (device, shader_name, error);
  if (*error < 0) {
    *error = -2;
    return;
  }

  VkComputePipelineCreateInfo pipeline_info {
    .sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .stage {
      .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
      .pNext = nullptr,
      .flags = 0,
      .stage = VK_SHADER_STAGE_COMPUTE_BIT,
      .module = mod,
      .pName = "main",
      .pSpecializationInfo = nullptr
    },
    .layout = pipeline_layout,
    .basePipelineHandle = VK_NULL_HANDLE,
    .basePipelineIndex = -1
  };

  if (vkCreateComputePipelines(device, VK_NULL_HANDLE, 1, &pipeline_info, nullptr, &pipeline) != VK_SUCCESS) {
    *error = -3;
  } else {
    *error = 0;
  }
}
