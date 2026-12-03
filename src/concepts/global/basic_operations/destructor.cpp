#include "../../../../headers/concepts/global.hpp"
#include <cstring>

Global::~Global () {
  SDL_Quit ();
  delete Global::single;
}
