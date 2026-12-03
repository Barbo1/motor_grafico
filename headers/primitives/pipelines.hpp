#pragma once

#include "./vulkan.hpp"
// ----------
// pipelines.
// ----------

void vulkan_create_pipeline_image_printing (
  // in.
  VkDevice& device, 
  swapChainInfo& swap_chain_info_ret,

  // out.
  VkPipeline& pipeline,
  VkPipelineLayout& pipeline_layout,
  VkDescriptorSetLayout& descriptors_layout,
  VkViewport& viewport,
  VkRect2D& scissor,
  int* error
);

void vulkan_create_pipeline_light (
  // in.
  VkDevice& device, 
  swapChainInfo& swap_chain_info_ret,

  // out.
  VkPipeline& pipeline,
  VkPipelineLayout& pipeline_layout,
  VkDescriptorSetLayout& descriptors_layout,
  VkViewport& viewport,
  VkRect2D& scissor,
  int* error
);

void vulkan_create_pipeline_fire (
  // in.
  VkDevice& device, 
  swapChainInfo& swap_chain_info_ret,

  // out.
  VkPipeline& pipeline,
  VkPipelineLayout& pipeline_layout,
  VkDescriptorSetLayout& descriptors_layout,
  VkViewport& viewport,
  VkRect2D& scissor,
  int* error
);

void vulkan_create_pipeline_light_printing (
  // in.
  VkDevice& device, 
  swapChainInfo& swap_chain_info_ret,

  // out.
  VkPipeline& pipeline,
  VkPipelineLayout& pipeline_layout,
  VkDescriptorSetLayout& descriptors_layout,
  VkViewport& viewport,
  VkRect2D& scissor,
  int* error
);
