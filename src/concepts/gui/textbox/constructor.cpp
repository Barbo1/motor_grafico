#include "../../../../headers/concepts/gui.hpp"
#include <cmath>
#include <cstdint>

TextBox::TextBox (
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
  int* error
) noexcept:
   background(background),
   gs(gs),
   position(position),
   dims(dims),
   letter_color(letter_color),
   xdev(0),
   letter_size(letter_size),
   text_len(0),
   max_len(max_len),
   curr_pos(0),
   config(0),
   window_start(0),
   window_end(1)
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
  this->cursor_dims = Dir2 (
    log2(letter_size) * 0.63092975f,
    gs->get_ascent (letter_size) - gs->get_descent (letter_size)
  );

  glb->begin (error, &this->text_area.texture, &background_color);
  if (*error < 0) { *error = -3; return; }
  glb->begin_recording ();
    glb->record_rectangle (
      Dir2 (this->cursor_dims.x() * 0.5f, this->dims.y() * 0.5f).round(), 
      this->cursor_dims * 0.5f, 
      this->letter_color
    );
  glb->end_recording ();
  glb->end (error);
  if (*error < 0) { *error = -4; return; }
}
