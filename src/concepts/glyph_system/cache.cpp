#include "../../../headers/concepts/glyph_system.hpp"
#include <cstdint>

void GlyphsSystem::cache (char16_t character, uint16_t size, SDL_Color color, int* error) {
  uint32_t key = GlyphsSystem::get_key(character, size, color);

  if (!this->cached_glyphs.contains(key) && this->is_meta) {
    const auto pos = this->mapping.find(character);
    if (pos == this->mapping.end()) {
      *error = 2;
      return;
    } else if (pos->second < this->glyphs.size()) {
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
        if (*error < 0) {
          SDL_FreeSurface (sur);
          *error = -2;
          return;
        }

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
        if (*error < 0) {
          *error = -3;
          return;
        }

        tex.texture = image;
        tex.alpha = 1.f;
        tex.index = glb->new_index_image();
      }

      const ttf_glyph_data& data = this->glyphs[pos->second];
      std::pair<Dir2, Dir2> bounding_box; 
      bounding_box.first = data.bounding_box.first * size;
      bounding_box.second = data.bounding_box.second * size;
      this->cached_glyphs.insert ({
        key, 
        {
          .image = tex, 
          .bounding_box = bounding_box, 
          .left_bearing = data.left_bearing * size
        }
      });
      *error = 0;
    } else {
      *error = -1;
    }
  } else {
    *error = 1;
  }
}
