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
  const Uint32 colori = 
    ((Uint32)color.r << 24) | 
    ((Uint32)color.g << 16) | 
    ((Uint32)color.b << 8) | 
    (Uint32)color.a;

  for (uint32_t i = 0; i < str.size(); i++) {

    const char16_t& character = static_cast<char16_t>(str[i]);
    uint64_t key = GlyphsSystem::get_key(character, size, colori);
    if (!this->cached_glyphs.contains(key) && this->is_meta) {

      Visualizer<FIG_CONSTANT> tex;
      SDL_Surface* sur = this->raster (character, size, color);
      if (sur != nullptr) {
        uint32_t w = sur->w;
        uint32_t h = sur->h;

        std::size_t image_size = h * w * sizeof(uint32_t);
        ImageGPU image = vulkan_create_image(
          this->glb->device, 
          this->glb->memdev, 
          this->glb->swap_chain_info,
          h, 
          w, 
          image_size, 
          this->glb->actual_offset, 
          error
        );
        if (*error < 0) {
          SDL_FreeSurface (sur);
          *error = -1;
          return Visualizer<FIG_CONSTANT>();
        }

        vulkan_charge_image(
          this->glb->device, 
          this->glb->memdev, 
          this->glb->swap_chain_info,
          image, 
          (void*)sur->pixels, 
          image_size, 
          error
        );
        SDL_FreeSurface (sur);
        if (*error < 0) {
          *error = -2;
          return Visualizer<FIG_CONSTANT>();
        }

        tex.texture = image;
        tex.alpha = 1.f;
        tex.index = glb->new_index_image();
      }
      this->cached_glyphs.insert ({key, tex});
    }
  }

  float xposition = 0.f;
  uint64_t i = 0;
  Visualizer<FIG_CONSTANT> texture (this->glb, dims.y(), dims.x(), error);
  if (*error) {
    *error = -3;
    return Visualizer<FIG_CONSTANT>();
  }

  glb->begin_recording ();
  glb->begin (error, &texture.texture, back_color);
  if (*error) {
    *error = -4;
    return Visualizer<FIG_CONSTANT>();
  }

  const float dimy = static_cast<float>(texture.texture.height);
  while (i < str.size () && xposition < texture.texture.width) {
    char16_t character = str[i];
    uint64_t key = GlyphsSystem::get_key (character, size, colori);
    auto founded = this->cached_glyphs.find(key);
    auto pos = this->mapping.find(character);

    if (
      pos != this->mapping.end() && 
      pos->second < this->glyphs.size() &&
      founded != this->cached_glyphs.end ()
    ) {
      const ttf_glyph_data& data = this->glyphs[pos->second];

      const Dir2 mid_point = data.bounding_box.second + data.bounding_box.first;
      Dir2 position (
        data.left_bearing * sizef + xposition + 0.5f * data.bounding_box.second.x() * sizef,
        0.5f * (dimy + sizef * (this->ascent + this->descent - mid_point.y()))
      );
      glb->record_image_ext (founded->second.texture, founded->second.index, position);

      xposition += sizef * this->advance_widths [
        std::min (pos->second, static_cast<uint16_t> (this->advance_widths.size () - 1))
      ];
    }
    i++;
  }

  if (xposition != 0.f) {
    glb->record_present_image_ext (error);
    if (*error) {
      *error = -5;
      return Visualizer<FIG_CONSTANT>();
    }
  }

  glb->end_recording ();
  glb->end (error);
  if (*error) {
    *error = -6;
    return Visualizer<FIG_CONSTANT>();
  }

  *error = 0;
  return texture;
}
