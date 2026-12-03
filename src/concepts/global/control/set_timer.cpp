#include "../../../../headers/concepts/global.hpp"

void Global::set_timer() {
  this->clock_ticks = SDL_GetTicks();
}
