#include "../../../../headers/primitives/vulkan.hpp"

#include <fstream>

VkShaderModule charge_module (VkDevice& device, std::string path, int* error) {
  VkShaderModule module {};
  std::fstream file;
  file.open(path, std::ios::in);
  if (!file.is_open()) {
    *error = -1;
    return module;
  }
  file.seekg(0, std::ios::end);
  int many = file.tellg();
  file.seekg(0, std::ios::beg);
  if (many <= 0) {
    file.close();
    *error = -2;
    return module;
  }

  uint32_t* file_code = new uint32_t[many];
  file.read((char*)file_code, many);
  
  VkShaderModuleCreateInfo create_info {
    .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .codeSize = static_cast<uint32_t>(many),
    .pCode = file_code,
  };
  if (vkCreateShaderModule (device, &create_info, nullptr, &module) != VK_SUCCESS) {
    delete [] file_code;
    *error = -3;
  } else {
    delete [] file_code;
    *error = 0;
  }
  return module;
}
