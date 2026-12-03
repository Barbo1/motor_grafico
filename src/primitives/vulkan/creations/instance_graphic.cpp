#include "../../../../headers/primitives/vulkan.hpp"
#include <string_view>

void vulkan_create_instance_for_graphic (
  // in.
  SDL_Window* window, 
  std::string_view window_name,
  
  // out.
  VkInstance& vk_instance, 
  int* error
) {
  uint32_t many_extension;
  SDL_Vulkan_GetInstanceExtensions(window, &many_extension, nullptr);
 
  VkApplicationInfo app_info{};
  app_info.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
  app_info.pApplicationName = window_name.data();
  app_info.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
  app_info.pEngineName = window_name.data();
  app_info.engineVersion = VK_MAKE_VERSION(1, 0, 0);
  app_info.apiVersion = VK_API_VERSION_1_3;

  const char** extensions = new const char*[many_extension];
  SDL_Vulkan_GetInstanceExtensions(window, &many_extension, extensions);
  const VkInstanceCreateInfo instance_creation_info = VkInstanceCreateInfo {
    .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .pApplicationInfo = &app_info,
    .enabledLayerCount = 0,
    .ppEnabledLayerNames = nullptr,
    .enabledExtensionCount = many_extension,
    .ppEnabledExtensionNames = extensions
  };

  if (vkCreateInstance(&instance_creation_info, nullptr, &vk_instance) != VK_SUCCESS) {
    *error = -1;
  } else {
    *error = 0;
  }
  
  delete [] extensions;
}
