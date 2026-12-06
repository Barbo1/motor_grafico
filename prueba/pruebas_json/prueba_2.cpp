#include "../../headers/primitives/file_processing.hpp"
#include "../../headers/concepts/image_modifier.hpp"
#include "../../headers/concepts/visualizer.hpp"
#include "../../headers/concepts/gui.hpp"
#include "../../headers/concepts/global.hpp"

#include <SDL2/SDL.h>
#include <SDL2/SDL_mouse.h>
#include <SDL2/SDL_render.h>
#include <cstdlib>
#include <iostream>
#include <cmath>
#include <string>
#include <string_view>

int main () {

  int error;
  Arena arena = Arena(1000*1000*4);
  DynamicalArena darena(1024 * 50);
  Global* glb = Global::create("ventana", SDL_Color {10, 10, 10, 0}, 10, 3, &error);
  if (error < 0) {
    std::cout << "problema inicializando global. Codigo: " << error << std::endl;
    std::exit(-1);
  }
  GlyphsSystem gs (glb, &arena, "../fuentes_letras/Aloevera-OVoWO.ttf", &error);
  if (error < 0) {
    std::cout << "problema inicializando glyphs system. Codigo: " << error << std::endl;
    std::exit(-1);
  }

  const std::vector<SDL_Scancode> keys = std::vector<SDL_Scancode> {
    SDL_SCANCODE_A, SDL_SCANCODE_B, SDL_SCANCODE_C, SDL_SCANCODE_D,
    SDL_SCANCODE_E, SDL_SCANCODE_F, SDL_SCANCODE_G, SDL_SCANCODE_H,
    SDL_SCANCODE_I, SDL_SCANCODE_J, SDL_SCANCODE_K, SDL_SCANCODE_L,
    SDL_SCANCODE_M, SDL_SCANCODE_N, SDL_SCANCODE_O, SDL_SCANCODE_P,
    SDL_SCANCODE_Q, SDL_SCANCODE_R, SDL_SCANCODE_S, SDL_SCANCODE_T,
    SDL_SCANCODE_U, SDL_SCANCODE_V, SDL_SCANCODE_W, SDL_SCANCODE_X,
    SDL_SCANCODE_Y, SDL_SCANCODE_Z, SDL_SCANCODE_SPACE, SDL_SCANCODE_BACKSPACE,
    SDL_SCANCODE_RIGHT, SDL_SCANCODE_LEFT, SDL_SCANCODE_RETURN
  };

  bool cont = true;
  SDL_Event event;

  if (error < 0) {
    std::cout << "problema inicializando textbox." << std::endl;
    return -1;
  }
  Dir2 textbox_dims = Dir2(150.f, 50.f);
  Visualizer<FIG_CONSTANT> textbox_background =
    ImageModifier::square(
      textbox_dims.y() + 10.f, 
      textbox_dims.x() + 10.f, 
      SDL_Color {.r=30, .g=30, .b=30, .a=255}
    ).cast(glb, &error);

  Label label_1 = Label (
    glb,
    &gs,
    arena,
    [&] (Dir2 pos) {
      glb->record_image (
        textbox_background.texture, 
        pos
      );
    },
    Dir2(600.f, 400.f),
    Dir2(350.f, 50.f),
    20,
    SDL_Color {.r=255, .g=255, .b=255, .a=255},
    SDL_Color {.r=30, .g=30, .b=30, .a=255},
    30,
    &error
  );
  if (error < 0) {
    std::cout << "problema inicializando label." << std::endl;
    return -1;
  }

  Label label_2 = Label (
    glb,
    &gs,
    arena,
    [&] (Dir2 pos) {
      glb->record_image (
        textbox_background.texture, 
        pos
      );
    },
    Dir2(600.f, 200.f),
    Dir2(750.f, 50.f),
    80,
    SDL_Color {.r=255, .g=255, .b=255, .a=255},
    SDL_Color {.r=30, .g=30, .b=30, .a=255},
    30,
    &error
  );
  if (error < 0) {
    std::cout << "problema inicializando label." << std::endl;
    return -1;
  }

  GuiComponent gui_inicio = GuiComponent(glb, 6, keys, &error);
  if (error != 0) {
    std::cout << "there is a problem with the gui" << std::endl;
    std::exit(-1);
  }

  gui_inicio.add(&label_1);
  gui_inicio.add(&label_2);
 
  JSONParser jparser_1 ("../prueba/pruebas_json/prueba_2_1.json", &darena, &error);
  if (error < 0) {
    std::cout << "there is a problem with parser 1. Code: " << error << std::endl;
    std::exit(-1);
  }
  jparser_1.begin_reading();
  label_1.set_text(jparser_1.get_string());
  for (const auto& c: jparser_1.get_string()) {
    std::cout << static_cast<char>(c);
  }
  std::cout << std::endl;
  
  JSONParser jparser_2 ("../prueba/pruebas_json/prueba_2_2.json", &darena, &error);
  if (error < 0) {
    std::cout << "there is a problem with parser 2. Code: " << error << std::endl;
    std::exit(-1);
  }
  jparser_2.begin_reading();
  for (const auto& c: jparser_2.get_string()) {
    std::cout << static_cast<char>(c);
  }
  std::cout << std::endl;
  label_2.set_text(jparser_2.get_string());

  while (cont) {

    /* Evaluacion de perifericos. */
    if (SDL_PollEvent(&event)) {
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
    gui_inicio.test(&error);
    if (error < 0) {
      std::cout << "error en test de gui. Codigo: " << error << "." << std::endl;
      std::exit(-1);
    }

    glb->begin(&error);
    if (error < 0) {
      std::cout << "error en begin. Codigo: " << error << "." << std::endl;
      std::exit(-1);
    }
    glb->begin_recording();
      glb->record_rectangle(
        Dir2(60, 60).round(), 
        Dir2(10, 10).round(), 
        SDL_Color{255, 255, 255, 255}
      );

      gui_inicio.print();
    
    glb->end_recording();
    glb->end(&error);
    if (error < 0) {
      std::cout << "error en end. Codigo: " << error << "." << std::endl;
      std::exit(-1);
    }
  } 
}
