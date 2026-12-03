#include "../../headers/concepts/image_modifier.hpp"
#include "../../headers/concepts/visualizer.hpp"
#include "../../headers/concepts/gui.hpp"
#include "../../headers/concepts/global.hpp"

#include <SDL2/SDL.h>
#include <SDL2/SDL_mouse.h>
#include <SDL2/SDL_render.h>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <cmath>
#include <string>
#include <string_view>

int main () {

  int error;
  Arena arena = Arena(1000*1000*4);
  Global* glb = Global::create("ventana", SDL_Color {10, 10, 10, 0}, 10, 3, &error);
  if (error < 0) {
    std::cout << "problema inicializando global. Codigo: " << error << std::endl;
    std::exit(-1);
  }
  GlyphsSystem gs (glb, &arena, "../fuentes_letras/Nostard-Medium.ttf", &error);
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

  Visualizer<FIG_CONSTANT> checkbox_deactivate = 
    ImageModifier::chargePNG("../images/checkbox_deactivate.png")
    .resize(40, 40)
    .cast(glb, &error);
  if (error < 0) {
    std::cout << "problema inicializando imagen 1. Codigo: " << error << std::endl;
    std::exit(-1);
  }
  Visualizer<FIG_CONSTANT> checkbox_activate = 
    ImageModifier::chargePNG("../images/checkbox_activate.png")
    .resize(40, 40)
    .cast(glb, &error);
  if (error < 0) {
    std::cout << "problema inicializando imagen 2. Codigo: " << error << std::endl;
    std::exit(-1);
  }

  Visualizer<FIG_CONSTANT> slider_sign = 
    ImageModifier::square(20, 6, SDL_Color {.r=200, .g=200, .b=200, .a=255})
    .cast(glb, &error);
  if (error < 0) {
    std::cout << "problema inicializando imagen 3. Codigo: " << error << std::endl;
    std::exit(-1);
  }
  Visualizer<FIG_CONSTANT> slider_base = 
    ImageModifier::square(4, 100, SDL_Color {.r=255, .g=0, .b=0, .a=255})
    .cast(glb, &error);
  if (error < 0) {
    std::cout << "problema inicializando imagen 4. Codigo: " << error << std::endl;
    std::exit(-1);
  }

  Visualizer<FIG_CONSTANT> slider_sign_2 = 
    ImageModifier::square(6, 20, SDL_Color {.r=200, .g=200, .b=200, .a=255})
    .cast(glb, &error);
  if (error < 0) {
    std::cout << "problema inicializando imagen 5. Codigo: " << error << std::endl;
    std::exit(-1);
  }
  Visualizer<FIG_CONSTANT> slider_base_2 = 
    ImageModifier::square(100, 4, SDL_Color {.r=255, .g=0, .b=0, .a=255})
    .cast(glb, &error);
  if (error < 0) {
    std::cout << "problema inicializando imagen 6. Codigo: " << error << std::endl;
    std::exit(-1);
  }

  Visualizer<FIG_CONSTANT> button_quiet = 
    ImageModifier::square(20, 40, SDL_Color {.r=0, .g=0, .b=255, .a=255})
    .cast(glb, &error);
  if (error < 0) {
    std::cout << "problema inicializando imagen 7. Codigo: " << error << std::endl;
    std::exit(-1);
  }
  Visualizer<FIG_CONSTANT> button_observed = 
    ImageModifier::square(20, 40, SDL_Color {.r=255, .g=0, .b=0, .a=255})
    .cast(glb, &error);
  if (error < 0) {
    std::cout << "problema inicializando imagen 8. Codigo: " << error << std::endl;
    std::exit(-1);
  }
  Visualizer<FIG_CONSTANT> button_selected = 
    ImageModifier::square(20, 40, SDL_Color {.r=0, .g=255, .b=0, .a=255})
    .cast(glb, &error);
  if (error < 0) {
    std::cout << "problema inicializando imagen 9. Codigo: " << error << std::endl;
    std::exit(-1);
  }

  auto print_checkbox_deactivate = [&] (Dir2 pos) {
    glb->record_image(checkbox_deactivate.texture, pos);
  };
  auto print_checkbox_activate = [&] (Dir2 pos) {
    glb->record_image(checkbox_activate.texture, pos);
  };
  auto print_slider_base = [&] (Dir2 pos) {
    glb->record_image(slider_base.texture, pos);
  };
  auto print_slider_sign = [&] (Dir2 pos) {
    glb->record_image(slider_sign.texture, pos);
  };
  auto print_slider_base_2 = [&](Dir2 pos) {
    glb->record_image(slider_base_2.texture, pos);
  };
  auto print_slider_sign_2 = [&](Dir2 pos) {
    glb->record_image(slider_sign_2.texture, pos);
  };
  auto print_button_quiet = [&](Dir2 pos) {
    glb->record_image(button_quiet.texture, pos);
  };
  auto print_button_observed = [&](Dir2 pos) {
    glb->record_image(button_observed.texture, pos);
  };
  auto print_button_selected = [&](Dir2 pos) {
    glb->record_image(button_selected.texture, pos);
  };

  bool cont = true;
  SDL_Event event;

  CheckBox check = CheckBox (
    print_checkbox_activate, 
    print_checkbox_deactivate,
    Dir2(200.f, 200.f),
    Dir2(40.f, 40.f),
    false
  );

  Slider slider_1 = Slider (
    print_slider_base,
    print_slider_sign,
    Dir2(200.f, 300.f),
    Dir2 (100.f, 16.f),
    Dir2(6.f, 20.f),
    1,
    SliderDirectionX
  );
  
  Slider slider_2 = Slider (
    print_slider_base_2,
    print_slider_sign_2,
    Dir2(200.f, 400.f),
    Dir2 (16.f, 100.f),
    Dir2(20.f, 6.f),
    6,
    SliderDirectionY
  );

  Button button = Button (
    print_button_selected,
    print_button_observed,
    print_button_quiet,
    Dir2(300.f, 200.f),
    Dir2(40.f, 20.f)
  );

  TextBox textbox = TextBox (
    glb,
    &gs,
    arena,
    nullptr,
    Dir2(500.f, 300.f),
    Dir2(150.f, 50.f),
    20,
    SDL_Color {.r=255, .g=255, .b=255, .a=255},
    SDL_Color {.r=30, .g=30, .b=30, .a=255},
    40,
    &error
  );
  if (error < 0) {
    std::cout << "problema inicializando textbox." << std::endl;
    return -1;
  }
  Visualizer<FIG_CONSTANT> textbox_background =
    ImageModifier::square(
      textbox.get_dimentions().y() + 10.f, 
      textbox.get_dimentions().x() + 10.f, 
      SDL_Color {.r=30, .g=30, .b=30, .a=255}
    ).cast(glb, &error);
  textbox.set_background_fn([&] (Dir2 pos) {
    glb->record_image(textbox_background.texture, pos);
  });

  Label label_1 = Label (
    glb,
    &gs,
    arena,
    [&] (Dir2 pos) {
      glb->record_image(
        textbox_background.texture, 
        pos
      );
    },
    Dir2(600.f, 400.f),
    Dir2(150.f, 50.f),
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

  GuiComponent gui_inicio = GuiComponent(glb, 6, keys, &error);
  if (error != 0) {
    std::cout << "there is a problem with the gui" << std::endl;
    std::exit(-1);
  }

  gui_inicio.add(&check);
  gui_inicio.add(&slider_1);
  gui_inicio.add(&slider_2);
  gui_inicio.add(&button);
  gui_inicio.add(&textbox);
  gui_inicio.add(&label_1);

  /* Creacion de lineas de colision. */
  uint32_t contador = 0;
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
    contador++;
    if (contador == 1000) {
      std::cout << "seteado" << std::endl;
      label_1.set_text(u"hola como andas?");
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

      if (gui_inicio.get_state(3) == GUIStateSelected) {
        std::u16string_view a = textbox.get_text();
        for (uint32_t i = 0; i < a.size(); i++) {
          std::cout << static_cast<char>(a[i]);
        }
        std::cout << std::endl;
      }
      gui_inicio.print();
    
    glb->end_recording();
    glb->end(&error);
    if (error < 0) {
      std::cout << "error en end. Codigo: " << error << "." << std::endl;
      std::exit(-1);
    }
  } 
}
