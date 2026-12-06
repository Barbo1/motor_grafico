#include "../headers/concepts/global.hpp"
#include "../headers/primitives/arena.hpp"
#include "../headers/concepts/visualizer.hpp"
#include "../headers/concepts/image_modifier.hpp"
#include "../headers/concepts/collision.hpp"
#include "../headers/concepts/gui.hpp"
#include "../headers/pr_objects/square.hpp"
#include "../headers/pr_objects/line.hpp"
#include "../headers/pr_objects/projectile.hpp"
#include "../headers/sp_objects/particle_source.hpp"

#include <SDL2/SDL.h>
#include <SDL2/SDL_video.h>
#include <cstdint>
#include <iostream>
#include <cmath>
#include <string>

std::u16string intToU16String(int value) {
  std::string str = std::to_string(value);
  return std::u16string(str.begin(), str.end());
}

std::u16string floatToU16String(float value) {
  std::string str = std::to_string(value);
  return std::u16string(str.begin(), str.end());
}

void configure_glyph_system (GlyphsSystem* gs, int* error) {
  SDL_Color color = SDL_Color {255,255,255,255};
  constexpr std::array<char16_t, 26 + 26 + 10 + 8> characters = {
    u'A', u'B', u'C', u'D', u'E', u'F', u'G', u'H', u'I', u'J',
    u'K', u'L', u'M', u'N', u'O', u'P', u'Q', u'R', u'S', u'T',
    u'U', u'V', u'W', u'X', u'Y', u'Z',

    u'a', u'b', u'c', u'd', u'e', u'f', u'g', u'h', u'i', u'j',
    u'k', u'l', u'm', u'n', u'o', u'p', u'q', u'r', u's', u't',
    u'u', u'v', u'w', u'x', u'y', u'z',

    u'0', u'1', u'2', u'3', u'4', u'5', u'6', u'7', u'8', u'9',

    u'_', u'?', u'!', u':', u',', u'.', u'/', u' '
  };
  for (const auto& character: characters) {
    gs->cache(character, 30, color, error);
    if (*error < 0)
      return;
  }
  gs->clear_meta();
}

Dir2 calculate_bound_curr_direction (
  const Dir2& bullet_max_begin, 
  const float& min_cos_angle_direction, 
  int x_mouse, 
  int y_mouse
) {
  Dir2 direction = (Dir2(x_mouse, y_mouse) - bullet_max_begin).normalize();
  float cos = std::max(std::abs(direction.x()), min_cos_angle_direction);
  return Dir2(cos, std::copysign(std::sqrt(1 - std::max(std::min(cos*cos, 1.f), 0.f)), direction.y()));
}

int main () {
  std::string name = "Ventana";
  int32_t error;
  Global* glb = Global::create(name, SDL_Color {30, 30, 30, 0}, 1100, 3, &error);
  if (error < 0) {
    std::cout << "error al inicializar." << std::endl;
    std::exit(-1);
  }

  Arena arena = Arena(1000*1000*8);
  DynamicalArena darena = DynamicalArena(10000*8);

  uint32_t width = glb->get_width();
  uint32_t height = glb->get_height();
  
  GlyphsSystem gs (glb, &arena, "../fuentes_letras/Nostard-Medium.ttf", &error);
  if (error < 0) {
    std::cout << "problema al cargar fuentes de letra." << std::endl;
    return -1;
  }
  configure_glyph_system (&gs, &error);
  if (error < 0) {
    std::cout << "problema al cargar letras en memoria." << std::endl;
    return -1;
  }

  const Uint8* key_array = SDL_GetKeyboardState(nullptr);
  bool cont = true;
  SDL_Event event;

  /* Creacion de objetos movibles. */
  SDL_Color color = SDL_Color {255,255,255,255};
  SDL_Color red = SDL_Color {255,0,0,255};
  SDL_Color cian = SDL_Color {0,255,255,255};

  /* limites del escenario */
  std::array<Line, 4> lines = std::array<Line, 4> {
    Line (Dir2 (0.f, 0.f), Dir2 ((float)width, 0.f)),
    Line (Dir2 (0.f, 0.f), Dir2 (0.f, (float)height)),
    Line (Dir2 ((float)width, (float)height), Dir2 ((float)width, 0.f)),
    Line (Dir2 ((float)width, (float)height), Dir2 (0.f, (float)height))
  };

  struct SquareElement {
    Visualizer<FIG_CONSTANT> texture;
    Square physical_body;
  };
  struct Canion {
    Visualizer<FIG_CONSTANT> rotation_engine;
    float width, height;
  };
 

  // informacion del jugados
  
  SquareElement player = SquareElement {
    .texture = ImageModifier::square(40, 40, color).cast(glb, &error),
    .physical_body = Square(AngDir2 (20.f, 20.f, 0.f), 20, 20, 2.f)
  };
  Canion player_canion = Canion {
    .rotation_engine = ImageModifier::circle(arena, 10, color).cast(glb, &error),
    .width = 4.f,
    .height = 20.f
  };



  // informacion del cajas

  std::array<SquareElement, 2> boxes = std::array<SquareElement, 2> {
    SquareElement {
      .texture = ImageModifier::square(200, 100, color).cast(glb, &error),
      .physical_body = Square(AngDir2 (600.f, 400.f, 0.f), 100, 50, 200.f, false)
    },
    SquareElement {
      .texture = ImageModifier::square(80, 80, color).cast(glb, &error),
      .physical_body = Square(AngDir2 (300.f, 200.f, 0.f), 40, 40, 200.f, false)
    }
  };


  // bullets.
  
  struct Bullet {
    ParticleSource<PS_EXPLOSION, 4, FT_LINEAR_N, FT_LINEAR_N> particles;
    Visualizer<FIG_CONSTANT> texture;
    Projectile physical_body;
    uint32_t many_collisions;
    bool present;
  };
  std::array<Bullet, 200> bullets;

  const float bullet_radio = 4.f;
  const float bullet_mass = 50.f;
  Visualizer<FIG_CONSTANT> bullet_img = ImageModifier::circle(arena, bullet_radio, cian).cast(glb, &error);
  Visualizer<FIG_CONSTANT> bullet_particles_img = ImageModifier::square(2, 2, cian).cast(glb, &error);

  for (uint32_t i = 0; i < bullets.size(); i++) {
    bullets[i] = Bullet {
      .particles = ParticleSource<PS_EXPLOSION, 4, FT_LINEAR_N, FT_LINEAR_N> (
        glb,
        AngDir2 (0.f, 0.f, 0.f),
        std::pair<float, float>{M_PI * 0.5f, M_PI * 1.5f},
        bullet_particles_img,
        5,
        0.5f,
        500
      ),
      .texture = bullet_img,
      .physical_body = Projectile (Dir2(), bullet_radio, bullet_mass),
      .many_collisions = 1,
      .present = false
    };
  }


  // Enemies.

  struct FlyingOrbs {
    Visualizer<FIG_CONSTANT> texture;
    Circle physical_body;
    int32_t life;
    int32_t ticks_until_shot;
    bool present;
  };
  const uint32_t ticks_until_shot_flying_orbs = 5000;
  std::array<FlyingOrbs, 10> enemies;
  
  {
    uint32_t gen_rand = glb->get_random() & 7;
    float radio = static_cast<float>(gen_rand + 30);
    enemies[0] = FlyingOrbs {
      .texture = ImageModifier::circle(arena, radio, red).cast(glb, &error),
      .physical_body = Circle (Dir2(600.f, 100.f), radio, 2.f),
      .life = 1 + (gen_rand > 4),
      .ticks_until_shot = ticks_until_shot_flying_orbs,
      .present = true 
    };
    enemies[0].physical_body.velocity.store(Dir2(0.01f, 0.1f));

    gen_rand = glb->get_random() & 7;
    radio = static_cast<float>(gen_rand + 30);
    enemies[1] = FlyingOrbs {
      .texture = ImageModifier::circle(arena, radio, red).cast(glb, &error),
      .physical_body = Circle (Dir2(400.f, 400.f), radio, 2.f),
      .life = 1 + (gen_rand > 4),
      .ticks_until_shot = ticks_until_shot_flying_orbs,
      .present = true 
    };
    enemies[1].physical_body.velocity.store(Dir2(0.01f, -0.1f));
  }


  // luces.
  MaskObjectList segments = {.obj = nullptr, .size = 0};
  for (const auto& box: boxes) {
    Dir2 pos = Dir2(box.physical_body.position);
    Dir2 D = Dir2(box.physical_body.dims);
    Dir2 P = Dir2(box.physical_body.dims).dir_mul(Dir2(-1.f, 1.f));

    MaskObject* ret_new = darena.alloc<MaskObject>();
    ret_new->point1.store(pos + D);
    ret_new->point2.store(pos + P);
    ret_new->next = segments.obj;
    segments.obj = ret_new;

    ret_new = darena.alloc<MaskObject>();
    ret_new->point1.store(pos + D);
    ret_new->point2.store(pos - P);
    ret_new->next = segments.obj;
    segments.obj = ret_new;
    
    ret_new = darena.alloc<MaskObject>();
    ret_new->point1.store(pos - D);
    ret_new->point2.store(pos + P);
    ret_new->next = segments.obj;
    segments.obj = ret_new;

    ret_new = darena.alloc<MaskObject>();
    ret_new->point1.store(pos - D);
    ret_new->point2.store(pos - P);
    ret_new->next = segments.obj;
    segments.obj = ret_new;

    segments.size += 4;
  }

  std::vector<std::pair<Light, MaskObjectList>> light_info = {
  {
    Light {
      .focal_line = {MemDir2(150.f, 10.f), MemDir2(200.f, 10.f)},
      .color = {.r = 1.0f, .g = 1.0f, .b = 1.0f, .p = 0.f},
      .position = MemDir2(175.f, -15.f),
      .intensity = 0.95f,
      .attenuation = 0.005f,
      .type = LightType::LT_FOCALIZED
    }, segments
  }, {
    Light {
      .focal_line = {},
      .color = {.r = 1.0f, .g = 1.0f, .b = 1.0f, .p = 0.f},
      .position = MemDir2(175.f, 10.f),
      .intensity = 0.9f,
      .attenuation = 0.1f,
      .type = LightType::LT_CENTERD
    }, segments
  }, {
    Light {
      .focal_line = {},
      .color = {.r = 1.0f, .g = .0f, .b = .0f, .p = 0.f},
      .position = MemDir2(0.f, 0.f),
      .intensity = 0.95f,
      .attenuation = 0.01f,
      .type = LightType::LT_CENTERD
    }, segments
  }, {
    Light {
      .focal_line = {},
      .color = {.r = 1.0f, .g = .0f, .b = .0f, .p = 0.f},
      .position = MemDir2(0.f, 0.f),
      .intensity = 0.95f,
      .attenuation = 0.01f,
      .type = LightType::LT_CENTERD
    }, segments
  }};


  // gui information
  Dir2 label_dims = Dir2(40.f, 40.f);
  Visualizer<FIG_CONSTANT> label_1_back =
    ImageModifier::square(
      label_dims.y() + 10.f, 
      label_dims.x() + 10.f, 
      SDL_Color { .r=30, .g=30, .b=30, .a =255 }
    ).cast(glb, &error);
  Label label_1 (
    glb,
    &gs,
    arena,
    [&] (Dir2 pos) { glb->record_image(label_1_back.texture, pos); },
    Dir2(60.f, 60.f),
    label_dims,
    20,
    SDL_Color {.r=255, .g=255, .b=255, .a=255},
    SDL_Color {.r=20, .g=20, .b=20, .a=255},
    30,
    &error
  );
  if (error < 0) {
    std::cout << "problema inicializando label." << std::endl;
    return -1;
  }

  label_dims = Dir2(400.f, 40.f);
  Visualizer<FIG_CONSTANT> label_2_back =
    ImageModifier::square(
      label_dims.y() + 10.f, 
      label_dims.x() + 10.f, 
      SDL_Color { .r=30, .g=30, .b=30, .a=255 }
    ).cast(glb, &error);
  Label label_2 (
    glb,
    &gs,
    arena,
    [&] (Dir2 pos) { glb->record_image(label_2_back.texture, pos); },
    Dir2(width - 300.f, 80.f),
    label_dims,
    50,
    SDL_Color {.r=255, .g=255, .b=255, .a=255},
    SDL_Color {.r=20, .g=20, .b=20, .a=255},
    30,
    &error
  );
  if (error < 0) {
    std::cout << "problema inicializando label." << std::endl;
    return -1;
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
  GuiComponent gui_inicio = GuiComponent(glb, 6, keys, &error);
  if (error != 0) {
    std::cout << "there is a problem with the gui" << std::endl;
    std::exit(-1);
  }

  gui_inicio.add(&label_2);
  gui_inicio.add(&label_1);
  

  // general information in the program.

  float player_vel = 0.2f;
  float amplitud_pos_margin = 0.365f; // max = 0.365f
  float shot_aperture_angle = M_PI / 18.f;
  float bullet_velocity_norm = 1.7f;
  uint32_t max_bullet_quantity = 100;
  int32_t ratio_bullet_generation_ms = 300;
  int32_t literaly_one_second = 1000;

  // program.
  int x_mouse, y_mouse;
  float real_player_vel = player_vel / (2.f * amplitud_pos_margin);
  float middle_pos_margin = 0.535f;
  float player_pos_margin = 0.5f;
  uint32_t many_bullets = max_bullet_quantity;
  int32_t time_to_next_bullet = ratio_bullet_generation_ms;
  float min_cos_angle_direction = std::cos(shot_aperture_angle);
  float aux_time_1 = 1.f, avg_time_1 = 0.f;
  
  glb->set_timer();
  while (cont) {
    SDL_Delay(16);

    /* Evaluacion de eventos. */
    while (SDL_PollEvent(&event));
    if (key_array[SDL_SCANCODE_ESCAPE])
      cont = false;
    if (key_array[SDL_SCANCODE_W])
      player_pos_margin = std::max(player_pos_margin - real_player_vel*glb->get_time(), 0.f);
    if (key_array[SDL_SCANCODE_S])
      player_pos_margin = std::min(player_pos_margin + real_player_vel*glb->get_time(), 1.f);

    // calculate view direction.
    uint32_t mask = SDL_GetMouseState(&x_mouse, &y_mouse);
    Dir2 bullet_max_begin = Dir2(2.f*player_canion.width + 2.f, 0.f) + Dir2(player.physical_body.position);
    Dir2 direction = calculate_bound_curr_direction (
      bullet_max_begin, 
      min_cos_angle_direction, 
      x_mouse, 
      y_mouse
    );
    float a = glb->get_time();
    aux_time_1 += 1.f;
    avg_time_1 += a;

    // calculating the metrics to show in the screen.
    if (literaly_one_second == 0) {
      std::u16string aux_str = intToU16String(many_bullets) + u" : " + intToU16String(max_bullet_quantity);
      label_1.set_text(aux_str);

      std::u16string aux_str_3 = u"tiempo: " + floatToU16String(a) + u", avg: " + floatToU16String(avg_time_1 / aux_time_1);
      label_2.set_text(aux_str_3);

      literaly_one_second = 1000;
    }

    gui_inicio.test(&error);
    if (error < 0) {
      std::cout << "error en test de gui. Codigo: " << error << "." << std::endl;
      std::exit(-1);
    }

    /* Render of the objects. */
    glb->begin(&error);
    if (error < 0) {
      std::cout << "error comenzando command buffer. Codigo: " << error << "." << std::endl;
      std::exit(-1);
    }
    
      glb->calculate_light(arena, darena, light_info, &error);
      if (error < 0) {
        std::cout << "problema en calculo de luces. Codigo: " << error << "." << std::endl;
        std::exit(-1);
      }

      // set initial position.
      player.physical_body.position.store(Dir2(
        width * 0.04, 
        height * (std::fmaf(std::fmaf(player_pos_margin, 2.f, -1.f), amplitud_pos_margin, middle_pos_margin))
      ));

      Dir2 relative = Dir2(player.physical_body.position) + Dir2(25.f, -1.f);
      Dir2 vech = direction * player_canion.height;
      Dir2 vecw = direction.percan() * player_canion.width;

      Dir2 canion_up_1 = vech + vecw + relative;
      Dir2 canion_up_2 = vech - vecw + relative;
      Dir2 canion_down_1 = -vecw + relative;
      Dir2 canion_down_2 = vecw + relative;
      Dir2 canion_mouth = (canion_up_1 + canion_up_2) * 0.5f;
      std::vector<Dir2> player_canion_aux = std::vector<Dir2>{
        canion_up_1, 
        canion_up_2, 
        canion_down_1, 
        canion_down_2
      };

      glb->begin_recording();

        player_canion.rotation_engine.draw(glb, relative);
        player.texture.draw(glb, player.physical_body.position);
        
        for (auto& box: boxes)
          box.texture.draw(glb, box.physical_body.position);

        for (auto& enemy: enemies)
          if (enemy.present)
            enemy.texture.draw(glb, enemy.physical_body.position);

        for (auto& bullet: bullets) {
          if (bullet.present)
            bullet.texture.draw(glb, bullet.physical_body.position);
          else if (bullet.particles.bursting())
            bullet.particles.draw();
        }

        light_info[0].first.focal_line[0].store(canion_up_1);
        light_info[0].first.focal_line[1].store(canion_up_2);
        light_info[0].first.position.store(direction.madd(player_canion.height - 10.f, relative));
        light_info[1].first.position.store(canion_mouth);

        if (enemies[0].present)
          light_info[2].first.position = enemies[0].physical_body.position;
        if (enemies[1].present)
          light_info[3].first.position = enemies[1].physical_body.position;

        glb->record_present_image_ext(&error);
        if (error < 0) {
          std::cout << "problema en presentacion de imagenes. Codigo: " << error << "." << std::endl;
          std::exit(-1);
        }
        glb->record_present_light();
        gui_inicio.print();

      glb->end_recording();
    glb->end(&error);
    if (error < 0) {
      std::cout << "problema en end. Codigo: " << error << "." << std::endl;
      std::exit(-1);
    }


    // posicionar balas.
    
    bool clicking = mask & SDL_BUTTON(SDL_BUTTON_LEFT);
    if (clicking && time_to_next_bullet == 0.f && many_bullets > 0) {
      bool finded = false;
      for (uint32_t i = 0; i < bullets.size() && !finded; i++) {
        if (!bullets[i].present && !bullets[i].particles.bursting()) {
          finded = true;
          many_bullets--;

          Dir2 bullet_begin = canion_mouth + direction * bullet_radio;
          bullets[i].physical_body = Projectile (bullet_begin, bullet_radio, bullet_mass);
          bullets[i].many_collisions = 1;
          bullets[i].present = true;
          bullets[i].physical_body.velocity.store(direction * bullet_velocity_norm);
        }
      }
      time_to_next_bullet = ratio_bullet_generation_ms;
    }


    // moving the movible obejcts.

    for (auto& enemy: enemies) {
      if (enemy.present) {
        enemy.physical_body.calculate_movement(glb, AngDir2());
        int32_t ticks = enemy.ticks_until_shot - glb->get_ticks();
        enemy.ticks_until_shot = std::max(0, ticks);
      }
    }

    /* Testing of the collitions. */
    for (uint32_t j = 0; j < enemies.size(); j++) {
      auto& enemy = enemies[j];
      if (enemy.present) {
        for (uint32_t i = j + 1; i < enemies.size(); i++)
          if (enemies[i].present && test_collision(enemies[i].physical_body, enemy.physical_body))
            resolve_collision(enemies[i].physical_body, enemy.physical_body);
        for (uint32_t i = 0; i < lines.size(); i++)
          if (test_collision(lines[i], enemy.physical_body))
            resolve_collision(lines[i], enemy.physical_body);
        for (uint32_t i = 0; i < boxes.size(); i++)
          if (test_collision(enemy.physical_body, boxes[i].physical_body))
            resolve_collision(enemy.physical_body, boxes[i].physical_body, true);
      }
    }
    for (auto& bullet: bullets) {
      if (bullet.present) {
        bullet.physical_body.calculate_future_movement(glb, AngDir2());

        bool collide = false;
        for (uint32_t i = 0; i < lines.size(); i++)
         collide |= test_collision(bullet.physical_body, lines[i]);
        for (uint32_t i = 0; i < boxes.size(); i++)
          collide |= test_collision(bullet.physical_body, boxes[i].physical_body);
        for (uint32_t i = 0; i < enemies.size(); i++)
          if (enemies[i].present)
            collide |= test_collision(bullet.physical_body, enemies[i].physical_body);

        bullet.physical_body.make_movement();

        if (collide) {
          bullet.present = false;

          Dir2 pos = bullet.physical_body.position;
          bullet.particles.set_position(pos);
          bullet.particles.burst();

          uint32_t i = 0;
          bool collide_with_enemies = true;
          while (collide_with_enemies && i < enemies.size()) {
            void* ptr1 = bullet.physical_body.col_obj;
            void* ptr2 = static_cast<void*>(&(enemies[i].physical_body));
            if (enemies[i].present && ptr1 == ptr2) {
              enemies[i].life--;
              enemies[i].present = enemies[i].life != 0;
              collide_with_enemies = false;
            }
            i++;
          }
        }
      } else if (bullet.particles.bursting())
        bullet.particles.calculate_movement(AngDir2());
    }
    
    int32_t delta_time = static_cast<int32_t>(glb->get_ticks());
    time_to_next_bullet = std::max(time_to_next_bullet - delta_time, 0);
    literaly_one_second = std::max(literaly_one_second - delta_time, 0);
    glb->set_timer();
  }
}
