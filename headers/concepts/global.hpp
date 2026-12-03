#pragma once 

#include <SDL2/SDL.h>
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include <cstdint>
#include <string>
#include <string_view>
#include <cstdlib>
#include <functional>
#include <span>
#include <map>

#include "../primitives/arena.hpp"
#include "../primitives/vulkan.hpp"

const std::size_t MAX_PIPELINE_IMAGES_SAMPLERS = 1024;
const std::size_t MAX_PIPELINE_IMAGES_BOXES = 4096;
const std::size_t MAX_LIGHT_SEGMENTS = 4096;
const std::size_t MAX_LIGHT_SOURCES = 256;
const std::size_t MANY_COMMAND_BUFFERS = 2;

struct Global {

  // state of the pipelines.
  struct VSPipelineState {
    VkPipeline pipeline;
    VkPipelineLayout pipeline_layout;
    VkDescriptorSetLayout layout_for_descriptor;
    VkViewport viewport;
    VkRect2D scissor;
  };

  // constant state.
  SDL_Window* window;
  VkInstance vk_instance;
  VkPhysicalDevice physical_device;
  VkDevice device;
  VkDeviceMemory memdev;
  VkSurfaceKHR surface;
  VkRenderingAttachmentInfo* render_att_info;
  VkRenderingInfo* render_info;
  swapChainInfo swap_chain_info;
  lightInfo light_state;

  // queue information.
  VkQueue Qgraphic;
  uint32_t qfamily;

  // pools.
  VkDescriptorPool descriptor_pool;
  VkCommandPool command_pool;

  // dynamic state.
  std::vector<VSCommandFence> command_buffers;
  std::vector<VSPipelineState> pipeline;
  std::vector<VkDescriptorSet> descriptors;
  uint32_t current_image;
  uint32_t current_command_buffer;

  // semaphores.
  VkSemaphore* submit_semaphores;
  VkSemaphore present_semaphore;

  // for extended images.
  struct InfoImages { 
    MemDir2 position; 
    MemDir2 dimention; 
    float angle; 
    float alpha; 
    float scale;
    uint32_t index;
  };
  std::vector<InfoImages> ext_images_info;
  std::vector<VkDescriptorImageInfo> ext_samplers;
  std::map<uint32_t, uint32_t> image_index_mapping;
  BufferGPU ext_images_info_buffer;

  /* configuration. */
  ImageGPU* c_print_image;
  SDL_Color c_bg_color;
  SDL_Color darkness_color;
  std::string c_window_name;
  std::size_t actual_offset;
  uint32_t image_index;
  Uint32 clock_ticks;

  /* singleton. */
  static Global* single;
  Global (
    std::string_view window_name, 
    SDL_Color bg_color,
    uint32_t max_descriptors, 
    uint32_t images_number, 
    int* error
  ) noexcept;

  using pipeline_func = std::function<void(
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
  )>;
  
  // --------------------------------
  // --------------------------------
  // --------------------------------

  static Global* create (
    std::string_view window_name, 
    SDL_Color bg_color,
    uint32_t max_descriptors, 
    uint32_t images_number, 
    int* error
  ) noexcept;
  ~Global ();

  // Internal information getters.
  uint32_t get_height ();
  uint32_t get_width ();

  // Wrapped information getters.
  SDL_Window* get_window ();

  // General getters.
  float get_time ();
  uint32_t get_ticks ();
  uint32_t get_random ();
  float get_random_f01 ();
  int32_t new_index_image ();

  // Adding functionalities.
  void add_pipeline (pipeline_func pipeline, int* error);
  void add_descriptor (uint32_t descriptor_layout_index, uint32_t many_allocs, int* error);
  void add_command_buffer (uint32_t many, int* error);

  // general flow control.
  void begin (int* error, ImageGPU* image = nullptr, SDL_Color* color = nullptr);
  void end (int* error);
  void set_timer ();

  // recordigs.
  void begin_recording ();
  void end_recording ();
  void record_rectangle (Dir2 position, Dir2 dimention, SDL_Color color);
  void record_image_clr (const ImageGPU& image, SDL_Color color);
  void record_image (const ImageGPU& image, Dir2 position);
  void record_image_dim (const ImageGPU& image, Dir2 position, Dir2 dimention);
  void record_image_ext (ImageGPU&, int32_t, AngDir2, float = 1.0, float = 1.0, int* = nullptr);
  void record_present_image_ext (int* error);
  void record_present_light ();
  void record_operation (
    uint32_t pipeline_index,
    uint32_t descriptor_index,
    uint32_t workload,
    const std::vector<VkDescriptorBufferInfo>& info_buffers_bind
  );

  // calculations.
  void calculate_light (
    Arena& arena,
    DynamicalArena& darena,
    std::span<std::pair<Light, MaskObjectList>, std::dynamic_extent> segments,
    int* error
  );
};
