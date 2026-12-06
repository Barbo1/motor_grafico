#include "../../../headers/concepts/glyph_system.hpp"
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_render.h>
#include <algorithm>
#include <cstdint>
#include <string_view>

Visualizer<FIG_CONSTANT> GlyphsSystem::image (
  std::u16string_view str, 
  uint16_t size, 
  SDL_Color color, 
  Dir2 dims, 
  int* error,
  SDL_Color* back_color
) {

  const float sizef = static_cast<float>(size);

  for (uint32_t i = 0; i < str.size(); i++) {
    const char16_t& character = str[i];
    cache (character, size, color, error);
    if (*error < 0) {
      *error = -1;
      return Visualizer<FIG_CONSTANT>();
    }
  }

  float xposition = 0.f;
  uint64_t i = 0;
  Visualizer<FIG_CONSTANT> texture (this->glb, dims.y(), dims.x(), error);
  if (*error) {
    *error = -2;
    return Visualizer<FIG_CONSTANT>();
  }

  glb->begin_recording ();
  glb->begin (error, &texture.texture, back_color);
  if (*error) {
    *error = -3;
    return Visualizer<FIG_CONSTANT>();
  }

  const float dimy = static_cast<float>(texture.texture.height);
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

  if (xposition != 0.f) {
    glb->record_present_image_ext (error);
    if (*error) {
      *error = -4;
      return Visualizer<FIG_CONSTANT>();
    }
  }

  glb->end_recording ();
  glb->end (error);
  if (*error) {
    *error = -5;
    return Visualizer<FIG_CONSTANT>();
  }

  *error = 0;
  return texture;
}
