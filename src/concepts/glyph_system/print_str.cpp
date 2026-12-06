#include "../../../headers/concepts/glyph_system.hpp"
#include <cstdint>
#include <string_view>

uint32_t GlyphsSystem::print (std::u16string_view str, uint16_t size, SDL_Color color, Dir2 position, int* error) {
  const float sizef = static_cast<float>(size);

  for (uint32_t i = 0; i < str.size(); i++) {
    const char16_t& character = str[i];
    cache (character, size, color, error);
    if (*error < 0) {
      *error = -1;
      return 0;
    }
  }

  float xposition = position.x();
  uint64_t i = 0;

  while (i < str.size () && xposition < this->glb->get_width()) {
    char16_t character = str[i];
    uint64_t key = GlyphsSystem::get_key (character, size, color);
    auto founded = this->cached_glyphs.find(key);
    auto pos = this->mapping.find(character);

    if (
      pos != this->mapping.end() && 
      founded != this->cached_glyphs.end ()
    ) {
      const Dir2 mid_point = 
        founded->second.bounding_box.second + 
        founded->second.bounding_box.first;
      Dir2 print_position (
        xposition + founded->second.left_bearing + 0.5f * founded->second.bounding_box.second.x(),
        std::round(position.y() + 0.5f * sizef * (this->ascent + this->descent) - mid_point.y())
      );
      glb->record_image_ext (
        founded->second.image.texture, 
        founded->second.image.index, 
        print_position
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
