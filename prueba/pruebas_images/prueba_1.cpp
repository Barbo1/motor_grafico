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

  bool cont = true;
  SDL_Event event;

  /* Creacion de objetos movibles. */
  std::vector<Visualizer<FIG_CONSTANT>> textures;
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basn0g01.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basn0g02.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basn0g04.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basn0g08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basn0g16.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basn2c08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basn2c16.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basn3p01.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basn3p02.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basn3p04.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basn3p08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basn4a08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basn4a16.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basn6a08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basn6a16.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>());

  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/tbbn0g04.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/tbbn2c16.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/tbbn3p08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/tbgn2c16.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/tbgn3p08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/tbrn2c08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/tbwn0g16.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/tbwn3p08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/tbyn3p08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/tp0n0g08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/tp0n2c08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/tp0n3p08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/tp1n3p08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/tm3n3p02.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>());

  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/f00n0g08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/f00n2c08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/f01n0g08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/f01n2c08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/f02n0g08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/f02n2c08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/f03n0g08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/f04n0g08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/f04n2c08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/f99n0g04.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>());

  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/pp0n2c16.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/pp0n6a08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/ps1n0g08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/ps1n2c16.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/ps2n0g08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/ps2n2c16.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>());

  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/oi9n2c16.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/oi9n0g16.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/oi4n2c16.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/oi4n0g16.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/oi2n2c16.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/oi1n2c16.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/oi1n0g16.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/oi2n0g16.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>());

  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/z00n2c08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/z03n2c08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/z06n2c08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/z09n2c08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>());

  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basi0g01.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basi0g02.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basi0g04.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basi0g08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basi0g16.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basi2c08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basi2c16.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basi3p01.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basi3p02.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basi3p04.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basi3p08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basi4a08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basi4a16.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basi6a08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/basi6a16.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>());

  /*
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xs1n0g01.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xs2n0g01.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xs4n0g01.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xs7n0g01.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xcrn0g04.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xlfn1g04.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xhdn0g08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xc1n0g08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xc9n2c08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xd0n2c08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xd3n2c08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xd9n2c08.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xdtn0g01.png", &error));
  textures.push_back (Visualizer<FIG_CONSTANT>(glb, "../images/pngs/xcsn0g01.png", &error));
  */

  glb->set_timer();
  while (cont) {
    SDL_Delay(16);
    glb->begin (&error);
    if (error < 0) {
      std::cout << "error en begin. Codigo: " << error << "." << std::endl;
      std::exit(-1);
    }

    glb->begin_recording();

      float posy = 50;
      float posx = 300;
      for (auto& tex: textures) {
        tex.draw (glb, AngDir2 (posx, posy, 0));
        posy += 50;
        if (posy == 550) {
          posy = 50;
          posx += 50;
        }
      }
      glb->record_present_image_ext(&error);
      if (error < 0) {
        std::cout << "error presentando imagenes. Codigo: " << error << "." << std::endl;
        std::exit(-1);
      }
    
    glb->end_recording();

    glb->end (&error);
    if (error < 0) {
      std::cout << "error en begin. Codigo: " << error << "." << std::endl;
      std::exit(-1);
    }

    /* Evaluacion de perifericos. */
    while (SDL_PollEvent(&event)) {
      switch (event.type) {
        case SDL_QUIT:
          cont = false;
          break;

        case SDL_KEYDOWN:
          switch (event.key.keysym.sym) {
            case SDLK_ESCAPE:
              cont = false;
              break;
          }
          break;
      }
    }
    glb->set_timer();
  } 
}
