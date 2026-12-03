#include "../../../../headers/concepts/global.hpp"
#include "../../../../headers/primitives/pipelines.hpp"

#include <cstdint>
#include <cstring>
#include <chrono>

Global::Global (
  std::string_view window_name, 
  SDL_Color bg_color,
  uint32_t max_descriptors, 
  uint32_t images_number, 
  int* error
) noexcept {

  this->actual_offset = 0;

  /* Initialization of SDL. */
  if (SDL_Init(SDL_INIT_VIDEO) < 0) { *error = -1; return; }
  
  /* Creation of window. */
  this->window = SDL_CreateWindow (
    window_name.data(), 
    SDL_WINDOWPOS_UNDEFINED, 
    SDL_WINDOWPOS_UNDEFINED, 
    0, 
    0, 
    SDL_WINDOW_FULLSCREEN_DESKTOP | SDL_WINDOW_VULKAN
  );
  if (this->window == nullptr) { SDL_Quit (); *error = -2; return; }
  
  // --------- creating the instance --------- 
  vulkan_create_instance_for_graphic (window, window_name, this->vk_instance, error);
  if (*error < 0) { SDL_Quit ();  *error = -3; return; }

  // --------- consulting physical devices --------- 
  vulkan_create_physical_device (
    this->vk_instance, 
    MAX_PIPELINE_IMAGES_SAMPLERS,
    MAX_PIPELINE_IMAGES_BOXES,
    this->physical_device, 
    this->qfamily, 
    error
  );
  if (*error < 0) { *error = -4; return; }

  // --------- creating the device --------- 
  vulkan_create_logical_device (
    this->physical_device, 
    this->qfamily, 
    this->device, 
    error
  );
  if (*error < 0) { *error = -5; return; }

  // --------- creating the device memory --------- 
  vulkan_create_device_memory (
    this->device,
    this->physical_device, 
    this->memdev,
    error
  );

  // --------- creating the swapchain --------- 
  if (!SDL_Vulkan_CreateSurface(window, vk_instance, &this->surface)) {
    *error = -6;
    return;
  }

  vulkan_create_swapchain(
    this->physical_device, 
    this->device, 
    this->surface, 
    this->window, 
    images_number, 
    swap_chain_info, 
    error
  );
  if (*error < 0) { *error = -7; return; }

  // --------- creating graphic queue --------- 
  vkGetDeviceQueue(this->device, this->qfamily, 0, &this->Qgraphic);

  // --------- creating descriptor pool --------- 
  vulkan_create_descriptor_pool (
    this->device, 
    this->descriptor_pool, 
    max_descriptors, 
    MAX_PIPELINE_IMAGES_SAMPLERS,
    error
  );
  if (*error < 0) { *error = -8; return; }

  // --------- creating command pool --------- 
  vulkan_create_command_pool (this->device, this->qfamily, this->command_pool, error);
  if (*error < 0) { *error = -9; return; }

  // --------- creating command buffers --------- 
  for (uint32_t i = 0; i < MANY_COMMAND_BUFFERS; i++) {
    this->command_buffers.push_back({});
    VSCommandFence& elem = this->command_buffers.back();

    vulkan_create_command_buffer (
      this->device,
      this->command_pool,
      elem.command_buffer,
      error
    );
    if (*error < 0) { *error = -10; return; }
    
    vulkan_create_fence (this->device, elem.fence, error);
    if (*error < 0) { *error = -11; return; }
  }

  // --------- creating images semaphores --------- 
  this->submit_semaphores = new VkSemaphore[swap_chain_info.many_images];
  for (uint32_t i = 0; i < swap_chain_info.many_images; i++) {
    vulkan_create_semaphore_binary(this->device, submit_semaphores[i], error);
    if (*error < 0) { *error = -12; return; }
  }
  vulkan_create_semaphore_binary(this->device, this->present_semaphore, error);
  if (*error < 0) { *error = -13; return; }

  // --------- intializing variables --------- 
  this->current_image = 0;
  this->current_command_buffer = 0;
  this->render_att_info = new VkRenderingAttachmentInfo;
  *this->render_att_info = VkRenderingAttachmentInfo {
    .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
    .pNext = nullptr,
    .imageView = swap_chain_info.swap_chain_image_views[0],
    .imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
    .resolveMode = VK_RESOLVE_MODE_NONE,
    .resolveImageView = VK_NULL_HANDLE,
    .resolveImageLayout = VK_IMAGE_LAYOUT_UNDEFINED,
    .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
    .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
    .clearValue {
      .color = {{ 0.0f, 0.0f, 0.0f, 1.0f }}
    }
  };

  this->render_info = new VkRenderingInfo;
  *this->render_info = VkRenderingInfo {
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
    .pColorAttachments = this->render_att_info,
    .pDepthAttachment = VK_NULL_HANDLE,
    .pStencilAttachment = VK_NULL_HANDLE
  };

  // --------- adding pipelines --------- 
  VSPipelineState pipstate;
  vulkan_create_pipeline_image_printing (
    this->device, 
    this->swap_chain_info, 
    pipstate.pipeline, 
    pipstate.pipeline_layout,
    pipstate.layout_for_descriptor,
    pipstate.viewport,
    pipstate.scissor,
    error
  );
  if (*error < 0) { *error = -14; return; }
  this->pipeline.push_back(pipstate);

  vulkan_create_pipeline_light (
    this->device, 
    this->swap_chain_info, 
    pipstate.pipeline, 
    pipstate.pipeline_layout,
    pipstate.layout_for_descriptor,
    pipstate.viewport,
    pipstate.scissor,
    error
  );
  if (*error < 0) { *error = -15; return; }
  this->pipeline.push_back(pipstate);

  vulkan_create_pipeline_light_printing (
    this->device, 
    this->swap_chain_info, 
    pipstate.pipeline, 
    pipstate.pipeline_layout,
    pipstate.layout_for_descriptor,
    pipstate.viewport,
    pipstate.scissor,
    error
  );
  if (*error < 0) { *error = -16; return; }
  this->pipeline.push_back(pipstate);

  // --------- adding descriptor --------- 
 
  VkDescriptorSet desc;
  vulkan_create_descriptor_set (
    this->device,
    this->descriptor_pool, 
    this->pipeline[0].layout_for_descriptor, 
    desc,
    error
  );
  if (*error < 0) { *error = -17; return; }
  this->descriptors.push_back(desc);

  vulkan_create_descriptor_set (
    this->device,
    this->descriptor_pool, 
    this->pipeline[1].layout_for_descriptor, 
    desc,
    error
  );
  if (*error < 0) { *error = -18; return; }
  this->descriptors.push_back(desc);

  vulkan_create_descriptor_set (
    this->device,
    this->descriptor_pool, 
    this->pipeline[2].layout_for_descriptor, 
    desc,
    error
  );
  if (*error < 0) { *error = -19; return; }
  this->descriptors.push_back(desc);

  
  // --------- needed buffers --------- 

  this->ext_images_info_buffer = vulkan_create_buffer_s2t (
    this->device, 
    this->memdev, 
    this->qfamily,
    MAX_PIPELINE_IMAGES_BOXES * sizeof(InfoImages), 
    8,
    actual_offset,
    error
  );
  if (*error < 0) { *error = -20; return; }

  this->light_state.light_lines = vulkan_create_buffer_s2t (
    this->device, 
    this->memdev, 
    this->qfamily,
    MAX_LIGHT_SEGMENTS * 4*sizeof(float), 
    8,
    actual_offset,
    error
  );
  if (*error < 0) { *error = -21; return; }
 
  this->light_state.light_indeces = vulkan_create_buffer_s2t (
    this->device, 
    this->memdev, 
    this->qfamily,
    (MAX_LIGHT_SEGMENTS >> 2) * sizeof(uint32_t), 
    8,
    actual_offset,
    error
  );
  if (*error < 0) { *error = -22; return; }
 
  this->light_state.light_groups = vulkan_create_buffer_s2t (
    this->device, 
    this->memdev, 
    this->qfamily,
    MAX_LIGHT_SOURCES * sizeof(GroupLight), 
    8,
    actual_offset,
    error
  );
  if (*error < 0) { *error = -23; return; }


  // --------- creating shadow info --------- 

  std::size_t image_height = this->swap_chain_info.decided_extent.height;
  std::size_t image_width = this->swap_chain_info.decided_extent.width;
  std::size_t image_size = image_height * image_width * sizeof(uint32_t);
  this->light_state.color = VkClearColorValue { .float32 = { 0.0f, 0.0f, 0.0f, 1.0f } };
  this->light_state.shadow_images = new ImageGPU[this->swap_chain_info.many_images];
  for (uint32_t i = 0; i < this->swap_chain_info.many_images; i++) {
    this->light_state.shadow_images[i] = vulkan_create_image(
      this->device, 
      this->memdev, 
      swap_chain_info,
      image_height, 
      image_width,
      image_size, 
      actual_offset, 
      error
    );
    if (*error < 0) { *error = -24; return; }

    vulkan_extend_images(
      this->device, 
      this->light_state.shadow_images[i], 
      swap_chain_info,
      error
    );
    if (*error < 0) { *error = -25; return; }
  }


  /* Initialization of configurations. */
  this->clock_ticks = SDL_GetTicks();
  this->c_bg_color = bg_color;
  this->c_window_name = window_name;
  this->darkness_color = SDL_Color {0, 0, 0, 0};

  /* Generation of random variables. */
  uint64_t seed = static_cast<uint64_t>(
    std::chrono::duration_cast<std::chrono::milliseconds>(
      std::chrono::system_clock::now().time_since_epoch()
    ).count()
  );
  srand(seed);
}
