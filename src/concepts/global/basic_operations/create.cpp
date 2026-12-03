#include "../../../../headers/concepts/global.hpp"

Global* Global::single {nullptr};
    
Global* Global::create (
  std::string_view window_name, 
  SDL_Color bg_color,
  uint32_t max_descriptors, 
  uint32_t images_number, 
  int* error
) noexcept {
  if (Global::single == nullptr)
    Global::single = new Global(
      window_name, 
      bg_color,
      max_descriptors, 
      images_number, 
      error
    );
  return Global::single;
}
