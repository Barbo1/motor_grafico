#include "../../headers/concepts/visualizer.hpp"
#include "../../headers/concepts/global.hpp"

#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_timer.h>
#include <cstdlib>
#include <cmath>
#include <iostream>

int main () {
  int error;
  Global* glb = Global::create("ventana", SDL_Color {10, 10, 10, 0}, 10, 3, &error);
  Visualizer<FIG_CONSTANT> tex;

  tex = Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xs1n0g01.png", &error);
  if (0 <= error) {
    std::cout << "imagen 1 debio lanzar error. Codigo: " << error << "." << std::endl;
    std::exit(-1);
  }

  tex = Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xs2n0g01.png", &error);
  if (0 <= error) {
    std::cout << "imagen 2 debio lanzar error. Codigo: " << error << "." << std::endl;
    std::exit(-1);
  }

  tex = Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xs4n0g01.png", &error);
  if (0 <= error) {
    std::cout << "imagen 2 debio lanzar error. Codigo: " << error << "." << std::endl;
    std::exit(-1);
  }

  tex = Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xs7n0g01.png", &error);
  if (0 <= error) {
    std::cout << "imagen 4 debio lanzar error. Codigo: " << error << "." << std::endl;
    std::exit(-1);
  }

  tex = Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xcrn0g04.png", &error);
  if (0 <= error) {
    std::cout << "imagen 5 debio lanzar error. Codigo: " << error << "." << std::endl;
    std::exit(-1);
  }

  tex = Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xlfn0g04.png", &error);
  if (0 <= error) {
    std::cout << "imagen 6 debio lanzar error. Codigo: " << error << "." << std::endl;
    std::exit(-1);
  }

  // esta prueba es para comprobar el checksum de IHDR, yo no lo hago.
  /*
  tex = Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xhdn0g08.png", &error);
  if (0 <= error) {
    std::cout << "imagen 7 debio lanzar error. Codigo: " << error << "." << std::endl;
    std::exit(-1);
  }
  */

  tex = Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xc1n0g08.png", &error);
  if (0 <= error) {
    std::cout << "imagen 8 debio lanzar error. Codigo: " << error << "." << std::endl;
    std::exit(-1);
  }

  tex = Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xc9n2c08.png", &error);
  if (0 <= error) {
    std::cout << "imagen 9 debio lanzar error. Codigo: " << error << "." << std::endl;
    std::exit(-1);
  }

  tex = Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xd0n2c08.png", &error);
  if (0 <= error) {
    std::cout << "imagen 10 debio lanzar error. Codigo: " << error << "." << std::endl;
    std::exit(-1);
  }

  tex = Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xd3n2c08.png", &error);
  if (0 <= error) {
    std::cout << "imagen 11 debio lanzar error. Codigo: " << error << "." << std::endl;
    std::exit(-1);
  }

  tex = Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xd9n2c08.png", &error);
  if (0 <= error) {
    std::cout << "imagen 12 debio lanzar error. Codigo: " << error << "." << std::endl;
    std::exit(-1);
  }

  tex = Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xdtn0g01.png", &error);
  if (0 <= error) {
    std::cout << "imagen 13 debio lanzar error. Codigo: " << error << "." << std::endl;
    std::exit(-1);
  }

  // esta prueba es para comprobar el checksum de IDAT, yo no lo hago.
  /*
  tex = Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xcsn0g01.png", &error);
  if (0 <= error) {
    std::cout << "imagen 14 debio lanzar error. Codigo: " << error << "." << std::endl;
    std::exit(-1);
  }
  */

  std::cout << std::endl << "Los errores deberian haber salido bien :)" << std::endl;
}
