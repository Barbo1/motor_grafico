#include "../../../headers/concepts/glyph_system.hpp"
#include <cstdint>

void GlyphsSystem::clear_glyph (char16_t character, uint16_t size, SDL_Color color) {
  uint32_t key = GlyphsSystem::get_key(character, size, color);
  this->cached_glyphs.extract (key);
}
