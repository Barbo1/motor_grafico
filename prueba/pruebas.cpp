#include "../headers/pr_objects/square.hpp"
#include "../headers/pr_objects/circle.hpp"
#include "../headers/pr_objects/line.hpp"
#include "../headers/concepts/collision.hpp"
#include "../headers/concepts/image_modifier.hpp"
#include "../headers/concepts/visualizer.hpp"
#include "../headers/concepts/global.hpp"
#include "../headers/sp_objects/impulse.hpp"
#include "../headers/sp_objects/particle_source.hpp"

#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>
#include <cstdint>
#include <cstdlib>
#include <vector>
#include <cmath>
#include <iostream>

int main () {
  std::string name = "Ventana";
  int error;
  Global* glb = Global::create(name, SDL_Color {30, 30, 30, 0}, 10, 3, &error);
  if (error < 0) {
    std::cout << "error al inicializar. codigo " << error << "." << std::endl;
    std::exit (-1);
  }

  Arena arena = Arena(1000*1000*4);
  uint32_t width = glb->get_width();
  uint32_t height = glb->get_height();

  bool cont = true;
  SDL_Event event;

  /* Creacion de objetos movibles. */
  srand(102);
  SDL_Color color = SDL_Color {255,255,255,255};

  std::vector<Circle> circles = std::vector<Circle>{
    Circle(AngDir2 (400.f, 400.f, 0.f), 19.f, 2.1f, 0.f, true),
    Circle(AngDir2 (470.f, 400.f, 0.f), 15.f, 2.1f, 0.f, true),
    Circle(AngDir2 (400.f, 470.f, 0.f), 25.f, 2.1f, 0.f, true),
    Circle(AngDir2 (490.f, 480.f, 0.f), 10.f, 2.1f, 0.f, true)
  };

  std::vector<Visualizer<FIG_CONSTANT>> circle_tex = std::vector<Visualizer<FIG_CONSTANT>>{
    ImageModifier::circle(arena, 19.f, color).cast(glb, &error),
    ImageModifier::circle(arena, 15.f, color).cast(glb, &error),
    ImageModifier::circle(arena, 25.f, color).cast(glb, &error),
    ImageModifier::circle(arena, 10.f, color).cast(glb, &error)
  };

  for (auto& cir: circles) {
    cir.velocity.store(AngDir2 (
      0.5f / (rand() % 4 + 1), 
      0.5f / (rand() % 4 + 1), 
      0.f
    ));
  }

  ImageModifier img_mod_2 = ImageModifier::chargePNG("../images/psic1.png");
  ImageModifier img_mod_1 = ImageModifier::square(40, 40, color);
  Visualizer<FIG_CONSTANT> c1_tex = (img_mod_1 & img_mod_2).cast(glb, &error);
  Square c1 = Square(AngDir2 (50.f, 60.f, 0.f), 20, 20, 2.1f, 0.3f, true);


  /* Creacion de estructura estatica. */

  color = SDL_Color {255,255,255,255};
  img_mod_2 = ImageModifier::chargePNG("../images/psic2.png");
  img_mod_1 = (ImageModifier::square(60, 200, color) & img_mod_2);
  Visualizer<FIG_CONSTANT> c2_tex = img_mod_1.resize(400, 60).rotate180().cast(glb, &error);
  Square c2 = Square(AngDir2 {200, 200, 0}, 30, 200, 4.6f, 0.3f, false);


  /* Creacion de lineas de colision. */

  std::vector<Line> lines = std::vector<Line>();
  lines.push_back(Line (Dir2 (0.f, 0.f), Dir2 ((float)width, 0.f)));
  lines.push_back(Line (Dir2 (0.f, 0.f), Dir2 (0.f, (float)height)));
  lines.push_back(Line (Dir2 ((float)width, (float)height), Dir2 ((float)width, 0.f)));
  lines.push_back(Line (Dir2 ((float)width, (float)height), Dir2 (0.f, (float)height)));

  AngDir2 g = AngDir2 (0.f, 0.98f, 0.f);
  //AngDir2 g_p = AngDir2 (0.f, 0.02f, 0.f);


  /* Impulso. */
  AngDir2 impulse_pos = AngDir2 (100.f, 100.f, 0.f);
  float height_impulse = 100.f;
  float width_impulse = 100.f;

  Impulse<IT_FAN, UT_POSITION, FT_LINEAR> impulse(
    glb, 
    impulse_pos, 
    height_impulse, 
    width_impulse,
    0.01f, 
    FanImpDir::FID_RIGHT
  );
  Visualizer<FIG_CONSTANT> behind = ImageModifier::square(
    2*height_impulse, 
    2*width_impulse, 
    SDL_Color{255,0,255,255}
  ).cast(glb, &error);

  /* Paricle source. */
  AngDir2 particles_position = AngDir2 (300.f, 100.f, 0.f);
  AngDir2 particles_position_1 = AngDir2 (300.f, 220.f, 0.f);
  ParticleSource<PS_SMOOTH, 50, FT_LINEAR_N, FT_LINEAR_N> parts (
    glb,
    particles_position,
    std::pair<float, float>{0.7853, M_PI - 0.7853},
    ImageModifier::square(5, 5, SDL_Color{255, 0, 0, 255}).cast(glb, &error),
    5,
    0.3f,
    40.2f,
    1200
  );
  parts.up();
  bool up_parts = true;

  Impulse<IT_FAN, UT_NONE, FT_CONSTANT> impulse_1 (glb, particles_position_1, AngDir2 (0.f, -0.2f, 0.f), 100.f, 100.f);
  Visualizer<FIG_CONSTANT> behind_1 = ImageModifier::square (200, 200, SDL_Color {255, 255, 0, 255}).cast (glb, &error);

  /* another particle soruce. */
  ParticleSource<PS_EXPLOSION, 10, FT_LINEAR_N, FT_LINEAR_N> parts_1 (
    glb,
    AngDir2 (400.f, 400.f, 0.f),
    std::pair<float, float>{0.7853, M_PI - 0.7853},
    ImageModifier::square(5, 5, SDL_Color{0, 255, 0, 255}).cast(glb, &error),
    5,
    0.2f,
    1200
  );
  parts_1.burst();

  glb->set_timer();
  while (cont) {
    SDL_Delay(16);

    /* Render of the objects. */
    glb->begin(&error);
    if (error < 0) {
      std::cout << "error comenzando command buffer. Codigo: " << error << "." << std::endl;
      std::exit(-1);
    }

      glb->begin_recording();
      
        behind.draw_plain(glb, impulse_pos);
        behind_1.draw_plain(glb, particles_position_1);
        c2_tex.draw_plain (glb, c2.position);

        c1_tex.draw (glb, c1.position);
        for (uint32_t i = 0; i < circles.size(); i++)
          circle_tex[i].draw (glb, circles[i].position);
        parts.draw();

        glb->record_present_image_ext(&error);
        if (error < 0) {
          std::cout << "error presentando imagenes. Codigo: " << error << "." << std::endl;
          std::exit(-1);
        }
      glb->end_recording();

    glb->end(&error);
    if (error < 0) {
      std::cout << "error finalizado command buffer. Codigo: " << error << "." << std::endl;
      std::exit(-1);
    }

    for (auto& cir: circles)
      cir.calculate_movement (glb, g + impulse.apply(cir) + impulse_1.apply(cir));
    c1.calculate_movement (glb, g + impulse.apply(c1) + impulse_1.apply(c1));
    parts.calculate_movement (AngDir2 ());
    parts_1.calculate_movement(AngDir2 ());

    /* Testing of the collitions. */
    for (auto& cir: circles) {
      if (test_collision(cir, c2)) 
        resolve_collision(cir, c2, true);
      if (test_collision(cir, c1)) 
        resolve_collision(cir, c1, true);
      for (Line& line: lines)
        if (test_collision(line, cir))
          resolve_collision(line, cir);
    }

    for (uint32_t i = 0; i < circles.size(); i++)
      for (uint32_t j = i + 1; j < circles.size(); j++)
        if (test_collision(circles[i], circles[j]))
          resolve_collision(circles[i], circles[j]);

    if (test_collision(c1, c2)) 
      resolve_collision(c1, c2);
    for (Line& line: lines)
      if (test_collision(line, c1))
        resolve_collision(line, c1);
    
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
            case SDLK_h:
              if (up_parts) 
                parts.down();
              else
                parts.up();
              up_parts = !up_parts;
              break;
          }
          break;
      }
    }

    glb->set_timer();
  } 
}
