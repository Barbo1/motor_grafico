#include "../../../headers/concepts/glyph_system.hpp"
#include <SDL2/SDL_stdinc.h>
#include <cstdint>

uint32_t GlyphsSystem::print (char16_t character, uint16_t size, SDL_Color color, Dir2 position, int* error) {
  uint32_t key = GlyphsSystem::get_key(character, size, color);

  cache (character, size, color, error);
  if (*error < 0) {
    *error = -1;
    return 0.f;
  }

  *error = 0;
  auto founded = this->cached_glyphs.find(key);
  auto pos = this->mapping.find(character);
  if (pos != this->mapping.end() && founded != this->cached_glyphs.end ()) {
    glb->record_image_ext (
      founded->second.image.texture, 
      founded->second.image.index, 
      position
    );
    return size * this->advance_widths [
      std::min(static_cast<std::size_t>(pos->second), this->advance_widths.size () - 1)
    ];
  } else {
    return 0;
  }
}
