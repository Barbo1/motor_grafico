#include "../../../headers/concepts/glyph_system.hpp"
#include <cstdint>

void GlyphsSystem::cache (char16_t character, uint16_t size, SDL_Color color, int* error) {
  uint32_t key = GlyphsSystem::get_key(
   character, 
   size, 
   ((Uint32)color.r << 24) | ((Uint32)color.g << 16) | ((Uint32)color.b << 8) | (Uint32)color.a
  );

  if (!this->cached_glyphs.contains(key) && this->is_meta) {
    Visualizer<FIG_CONSTANT> tex;
    SDL_Surface* sur = this->raster (character, size, color);
    if (sur != nullptr) {
      std::size_t size = sur->h * sur->w * sizeof(uint32_t);
      ImageGPU image = vulkan_create_image(
        this->glb->device, 
        this->glb->memdev, 
        this->glb->swap_chain_info,
        sur->h, 
        sur->w, 
        size, 
        this->glb->actual_offset, 
        error
      );
      vulkan_charge_image(
        this->glb->device, 
        this->glb->memdev, 
        this->glb->swap_chain_info,
        image, 
        (void*)sur->pixels, 
        size, 
        error
      );
      SDL_FreeSurface (sur);

      tex.texture = image;
      tex.alpha = 1.f;
      tex.index = glb->new_index_image();
    }
    this->cached_glyphs.insert ({key, tex});
  }
  *error = 0;
}
