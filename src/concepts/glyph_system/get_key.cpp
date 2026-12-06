#include "../../../headers/concepts/glyph_system.hpp"
#include <cstdint>

uint64_t GlyphsSystem::get_key(char16_t character, uint16_t size, SDL_Color color) {
  const Uint32 colori = 
    ((Uint32)color.r << 24) | 
    ((Uint32)color.g << 16) | 
    ((Uint32)color.b << 8) | 
    (Uint32)color.a;
  return (
    size && character ? 
    ((uint64_t)colori << 32) | ((uint64_t)size << 16) | (uint64_t)character 
    : 0
  );
}
