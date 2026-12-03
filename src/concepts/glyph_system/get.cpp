#include "../../../headers/concepts/glyph_system.hpp"
#include <cstdint>
#include <string_view>

float GlyphsSystem::get_ascent (float size) {
  return this->ascent * size;
}

float GlyphsSystem::get_descent (float size) {
  return this->descent * size;
}
    
float GlyphsSystem::get_max_advance (float size) {
  return this->max_advance * size;
}

float GlyphsSystem::get_left_bearing(char16_t character, float size) {
  auto pos = this->mapping.find(character);
  if (pos != this->mapping.end() && pos->second < this->glyphs.size()) {
    return this->glyphs[pos->second].left_bearing * size;
  } else {
    return 0;
  }
}

float GlyphsSystem::get_length (std::u16string_view str, uint32_t many, float size) {
  float total_length = 0.f;
  float sizef = static_cast<float>(size);
  for (uint32_t i = 0; i < many; i++) {
    const char16_t& character = str[i];
    auto pos = this->mapping.find(character);
    if (pos != this->mapping.end()) {
      total_length += (
        pos->second < this->advance_widths.size () ? 
          this->advance_widths[pos->second] : 
          this->advance_widths.back()
      ) * sizef;
    }
  }

  return total_length;
}
