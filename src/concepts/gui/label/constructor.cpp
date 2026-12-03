#include "../../../../headers/concepts/gui.hpp"
#include <cmath>

Label::Label (
  Global* glb,
  GlyphsSystem* gs,
  Arena& arena,
  std::function<void(Dir2)> background,
  Dir2 position, 
  Dir2 dims,
  uint32_t max_len,
  SDL_Color letter_color,
  SDL_Color background_color,
  uint32_t letter_size,
  int *error
) noexcept:
   background(background),
   gs(gs),
   position(position),
   dims(dims),
   letter_color(letter_color),
   letter_size(letter_size),
   max_len(max_len),
   text_len(0),
   config(0)
{
  this->text = arena.talloc<char16_t>(max_len);
  if (*error < 0) { *error = -1; return; }

  this->text_area = Visualizer<FIG_CONSTANT>(
    glb,
    dims.y(),
    dims.x(),
    error
  );
  if (*error < 0) { *error = -2; return; }

  this->background_color = background_color;

  glb->begin (error, &this->text_area.texture, &this->background_color);
  if (*error < 0) { *error = -3; return; }
  glb->begin_recording ();
    glb->record_image_ext (this->text_area.texture, this->text_area.index, position.round ());
    glb->record_present_image_ext (error);
    if (*error < 0) { *error = -4; return; }
  glb->end_recording ();
  glb->end (error);
  if (*error < 0) { *error = -5; return; }
}
