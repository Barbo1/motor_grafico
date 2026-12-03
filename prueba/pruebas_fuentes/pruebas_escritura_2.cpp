#include "../../headers/concepts/global.hpp"
#include "../../headers/concepts/glyph_system.hpp"

#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_stdinc.h>
#include <SDL2/SDL_surface.h>
#include <cmath>
#include <cstdint>
#include <string>
#include <iostream>

int main () {
  int error;
  Global* glb = Global::create("Ventana", SDL_Color {30, 30, 30, 0}, 10, 3, &error);
  if (error < 0) {
    std::cout << "error al inicializar ventana." << std::endl;
    std::exit(-1);
  }
  Arena arena = Arena(1000*1000*4);

  bool cont = true;
  SDL_Event event;

  /*
    ArianaVioleta-dz2K
    Nostard-Medium
    Aloevera-OVoWO
    TrenchThin-aZ1J
  */
  std::string path = "../fuentes_letras/Nostard-Medium.ttf";
  GlyphsSystem gs (glb, &arena, path, &error);
  if (error != 0) {
    std::cout << "error al inicializar glyph system." << std::endl;
    std::exit (-1);
  }

  char16_t letras[36] = {
    u'a', u'b', u'c', u'd', u'e', u'f', u'g', u'h', u'i',
    u'j', u'k', u'l', u'm', u'n', u'o', u'p', u'q', u'r',
    u's', u't', u'u', u'v', u'w', u'x', u'y', u'z', u'0',
    u'1', u'2', u'3', u'4', u'5', u'6', u'7', u'8', u'9'
  };

  uint32_t pos = 0;
  SDL_Color color_1 = SDL_Color {.r = 255, .g = 0, .b = 255, .a = 255};
  gs.cache(u'a', 40, color_1, &error);
  gs.cache(u'b', 40, color_1, &error);
  gs.cache(u'o', 40, color_1, &error);

  float min = 20.f;
  float max = 520.f;
  uint64_t count = 0;
  float size = max;
  float inv;
  while (cont) {
    SDL_Delay(16);

    glb->begin(&error);
    if (error < 0) {
      std::cout << "error en begin." << std::endl;
      std::exit(-1);
    }
    glb->begin_recording();

      gs.print (letras[pos], static_cast<uint64_t>(size), color_1, Dir2 {120.f, 120.f}, &error);

      //gs.print(u'ä', 320, Dir2 {0.f, 0.f});
      //Dir2 res;
      //res = Dir2(138.38, 76.5).round();
      //SDL_SetRenderDrawColor(glb->get_render(), 255, 0, 0, 255);
      //SDL_RenderDrawPoint (glb->get_render(), static_cast<uint64_t>(res.x), static_cast<uint64_t>(res.y));
      //res = Dir2(134.64, 75.14).round();
      //SDL_SetRenderDrawColor(glb->get_render(), 0, 255, 0, 255);
      //SDL_RenderDrawPoint (glb->get_render(), static_cast<uint64_t>(res.x), static_cast<uint64_t>(res.y));
      //res = Dir2(130.56, 75.14).round();
      //SDL_SetRenderDrawColor(glb->get_render(), 0, 255, 255, 255);
      //SDL_RenderDrawPoint (glb->get_render(), static_cast<uint64_t>(res.x), static_cast<uint64_t>(res.y));
      
      glb->record_present_image_ext(&error);
      if (error < 0) {
        std::cout << "error en presentacion de imagenes." << std::endl;
        std::exit(-1);
      }

    glb->end_recording();
    glb->end(&error);
    if (error < 0) {
      std::cout << "error en end." << std::endl;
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
            case SDLK_SPACE:
              count = 0;
              inv = static_cast<float>(count & 1023) / 1024.f;
              size = (1.f - inv) * max + inv * min;
              pos = (pos + 1) % 36;
              break;
            case SDLK_r:
              count++;
              inv = static_cast<float>(count & 1023) / 1024.f;
              size = (1.f - inv) * max + inv * min;
              break;
          }
          break;
      }
    }
  } 
}
