#pragma once

#include "./vectors.hpp"

#include <SDL2/SDL.h>
#include <SDL2/SDL_vulkan.h>
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>
#include <cstdint>
#include <string>
#include <cstdlib>
#include <vector>

const std::size_t MEMORY_IN_DEVICE = 1024 * 1024 * 50;
const uint32_t MAXSET = 10;

enum VSBufferOperationType {
  BOTInvalid,
  BOTRead,
  BOTWrite,
  BOTWRead
};

// semaphores with timelines.
struct VSSemaphore {
  VkSemaphore semaphore;
  uint64_t timeline;
};

// command buffers with fences.
struct VSCommandFence {
  VkCommandBuffer command_buffer;
  VkFence fence;
};

struct BufferGPU {
  VkBuffer data;
  VSSemaphore semaphore;
  std::size_t size;
  std::size_t real_size;
  std::size_t offset;
  VSBufferOperationType optype;
};

struct ImageExtension {
  VkSampler sampler;
  VkImageView view;
};
struct ImageGPU {
  VkImage image;
  std::size_t height, width;
  std::size_t size;
  std::size_t offset;
  ImageExtension* extension;
};

// state for swapchains.
struct swapChainInfo {
  VkSwapchainKHR swap_chain;
  VkExtent2D decided_extent;
  VkFormat decided_format;
  uint32_t many_images;
  VkImage* swap_chain_image;
  VkImageView* swap_chain_image_views;
  VkSampler* swap_chain_image_sampler;
};

struct alignas(16) lightInfo {
  VkClearColorValue color;
  ImageGPU* shadow_images;
  BufferGPU light_lines, light_groups, light_indeces;
};



// ------------------
// vulkan primitives.
// ------------------

VkShaderModule charge_module (VkDevice& device, std::string path, int* error);

void vulkan_create_instance_for_graphic (
  SDL_Window* window, 
  std::string_view window_name,
  VkInstance& vk_instance, 
  int* error
);

void vulkan_create_compute_pipeline (
  VkDevice& device, 
  std::string shader_name,
  VkDescriptorSetLayout& descriptor_layout,
  VkPipeline& pipeline,
  VkPipelineLayout pipeline_layout,
  int* error
);

void vulkan_create_swapchain(
  VkPhysicalDevice& physical_device, 
  VkDevice& device, 
  VkSurfaceKHR& surface, 
  SDL_Window* window,
  uint32_t waited_frames,
  swapChainInfo& swap_chain_info_ret,
  int* error
);


// ------------------
// device management.
// ------------------

void vulkan_create_physical_device(
  VkInstance& vk_instance, 
  std::size_t max_pipeline_images_samplers,
  std::size_t max_pipeline_images_boxes,
  VkPhysicalDevice& physical_device, 
  uint32_t& qfamily, 
  int* error
);

void vulkan_create_logical_device(
  VkPhysicalDevice& physical_device, 
  uint32_t qfamily,
  VkDevice& device, 
  int* error
);

void vulkan_create_device_memory (
  VkDevice& device,
  VkPhysicalDevice& physical_device, 
  VkDeviceMemory& memdev,
  int* error
);

int32_t vulkan_deduce_physical_memory_properties_index(
  VkPhysicalDevice &device, 
  VkMemoryPropertyFlags props
);


// -------------------
// buffers management.
// -------------------

BufferGPU vulkan_create_buffer_s2t (
  VkDevice& device, 
  VkDeviceMemory& memdev, 
  uint32_t queue_number,
  std::size_t size, 
  std::size_t workload_size_mask,
  std::size_t& actual_offset,
  int* error
);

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
);

void vulkan_charge_buffer (
  VkDevice& device, 
  VkDeviceMemory& memdev, 
  BufferGPU& buffer, 
  void* data,
  std::size_t many_bytes,
  int* error
);

void vulkan_wait_buffer_ready (VkDevice& device, BufferGPU& buffer, int* error);


// ------------------
// images management.
// ------------------

ImageGPU vulkan_create_image (
  VkDevice& device, 
  VkDeviceMemory& memdev, 
  swapChainInfo& swap_chain_info,
  std::size_t height, 
  std::size_t width, 
  std::size_t size,
  std::size_t& actual_offset,
  int* error
);

void vulkan_charge_image (
  VkDevice& device, 
  VkDeviceMemory& memdev, 
  swapChainInfo& swap_chain_info,
  const ImageGPU& image,
  void* data, 
  std::size_t many_bytes,
  int* error
);

void vulkan_print_image (
  const VkImage& src_image,
  const VkImage& dst_image,
  VkCommandBuffer& command_buffer,
  Dir2 position,
  Dir2 image_dimention,
  Dir2 print_dimention
);

void vulkan_copy_image (
  const VkImage& src_image,
  const VkImage& dst_image,
  VkCommandBuffer& command_buffer,
  Dir2 dimention
);

void vulkan_extend_images (
  VkDevice& device, 
  ImageGPU& image, 
  swapChainInfo& swap_chain_info,
  int* error
);


// -----------------------
// descriptors management.
// -----------------------

void vulkan_create_descriptor_pool (
  VkDevice& device, 
  VkDescriptorPool& descriptor_pool, 
  uint32_t many_storages, 
  uint32_t max_image_samplers, 
  int* error
);

void vulkan_create_descriptor_layout (
  VkDevice& device, 
  const std::vector<VkDescriptorSetLayoutBinding>& descriptor,
  VkDescriptorSetLayout& desc, 
  int* error
);

void vulkan_create_descriptor_set (
  VkDevice& device,
  VkDescriptorPool& descriptor_pool, 
  VkDescriptorSetLayout& layout_for_descriptor, 
  VkDescriptorSet& descriptor_set,
  int* error
);


// ---------------------------
// command buffers management.
// ---------------------------

void vulkan_create_command_pool (
  VkDevice& device, 
  uint32_t qfamily,
  VkCommandPool& command_pool,
  int* error
);

void vulkan_create_command_buffer (
  VkDevice& device,
  VkCommandPool& command_pool,
  VkCommandBuffer& command_buffer,
  int* error
);


// -----------------
// synchronization .
// -----------------

void vulkan_create_fence (
  VkDevice& device, 
  VkFence& fence, 
  int* error
);

void vulkan_create_semaphore_binary (
  VkDevice& device, 
  VkSemaphore& semaphore, 
  int* error
);

void vulkan_create_semaphore_counting (
  VkDevice& device, 
  VkSemaphore& semaphore, 
  int* error
);
