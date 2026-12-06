#include "../../../headers/concepts/glyph_system.hpp"
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_render.h>
#include <cstdint>
#include <string_view>

float GlyphsSystem::fill (
  std::u16string_view str, 
  uint16_t size, 
  SDL_Color color, 
  Visualizer<FIG_CONSTANT>& texture, 
  int* error,
  float xdev
) {

  for (uint32_t i = 0; i < str.size(); i++) {
    const char16_t& character = str[i];
    cache (character, size, color, error);
    if (*error < 0) {
      return 0.f;
    }
  }

  const float sizef = static_cast<float>(size);
  const float dimy = static_cast<float>(texture.texture.height);
  float xposition = xdev;

  uint64_t i = 0;
  while (i < str.size () && xposition < texture.texture.width) {
    char16_t character = str[i];
    uint32_t key = GlyphsSystem::get_key(character, size, color);
    auto founded = this->cached_glyphs.find(key);
    auto pos = this->mapping.find(character);

    if (pos != this->mapping.end() && founded != this->cached_glyphs.end ()) {
      const Dir2 mid_point = 
        founded->second.bounding_box.second + 
        founded->second.bounding_box.first;
      float x = 
        founded->second.left_bearing + xposition +
        0.5f * founded->second.bounding_box.second.x();
      float y = std::round(0.5f * (dimy + sizef * (this->ascent + this->descent) - mid_point.y()));

      glb->record_image_ext (
        founded->second.image.texture, 
        founded->second.image.index, 
        Dir2 (x, y)
      );
      xposition += sizef * this->advance_widths [
        std::min (pos->second, static_cast<uint16_t> (this->advance_widths.size () - 1))
      ];
    }
    i++;
  }

  *error = 0;
  return xposition;
}
