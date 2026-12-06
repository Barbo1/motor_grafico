#include "../../../headers/concepts/glyph_system.hpp"
#include <cstdint>

bool GlyphsSystem::is_cached (char16_t character, uint16_t size, SDL_Color color) {
  uint32_t key = GlyphsSystem::get_key(character, size, color);
  return this->cached_glyphs.find(key) != this->cached_glyphs.end();
}
