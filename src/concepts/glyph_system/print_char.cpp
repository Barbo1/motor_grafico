#include "../../../headers/concepts/glyph_system.hpp"
#include <SDL2/SDL_stdinc.h>
#include <cstdint>

uint32_t GlyphsSystem::print (char16_t character, uint16_t size, SDL_Color color, Dir2 position, int* error) {
  uint32_t w = 0, h;
  Uint32 colori = ((Uint32)color.r << 24) & ((Uint32)color.g << 16) & ((Uint32)color.b << 8) & (Uint32)color.a;
  uint32_t key = GlyphsSystem::get_key(character, size, colori);

  if (!this->cached_glyphs.contains(key) && this->is_meta) {
    Visualizer<FIG_CONSTANT> tex;
    SDL_Surface* sur = this->raster (character, size, color);
    if (sur != nullptr) {
      w = sur->w;
      h = sur->h;

      std::size_t size = h * w * sizeof(uint32_t);
      ImageGPU image = vulkan_create_image (
        this->glb->device, 
        this->glb->memdev, 
        this->glb->swap_chain_info,
        h, 
        w, 
        size,
        this->glb->actual_offset,
        error
      );
      if (*error < 0) {
        SDL_FreeSurface (sur);
        *error = -1;
        return 0;
      }

      vulkan_charge_image (
        this->glb->device, 
        this->glb->memdev, 
        this->glb->swap_chain_info,
        image, 
        (void*)sur->pixels, 
        size, 
        error
      );
      SDL_FreeSurface (sur);
      if (*error < 0) {
        *error = -2;
        return 0;
      }

      tex.texture = image;
      tex.alpha = 1.f;
      tex.index = glb->new_index_image();
    }
    this->cached_glyphs.insert ({key, tex});
  }

  *error = 0;
  auto founded = this->cached_glyphs.find(key);
  auto pos = this->mapping.find(character);
  if (pos != this->mapping.end() && founded != this->cached_glyphs.end ()) {
    glb->record_image_ext (founded->second.texture, founded->second.index, position);
    return size * this->advance_widths [
      std::min(static_cast<std::size_t>(pos->second), this->advance_widths.size () - 1)
    ];
  } else {
    return 0;
  }
}
