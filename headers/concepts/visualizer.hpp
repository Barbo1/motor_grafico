#pragma once

#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_stdinc.h>
#include <SDL2/SDL_surface.h>
#include <cstdint>
#include <string>

#include "./global.hpp"
#include "../primitives/vectors.hpp"

enum VisualType {
  FIG_CONSTANT,
  FIG_SEQUENCE,
};

class ImageModifier;
class GlyphsSystem;

/* This kind of Visualizer represents a bidimentional texture. */
template <VisualType T>
class Visualizer {
  public:
    ImageGPU texture;
    float alpha;
    int32_t index;

    // not use directly.
    Visualizer (Global* glb, int height, int width, Uint32* pixels, int* error) noexcept;
    Visualizer (Global* glb, const std::string& path, int* error) noexcept;
    Visualizer (Global* glb, int height, int width, int* error) noexcept;

    Visualizer () noexcept;
    Visualizer (const Visualizer& texture) noexcept;
    Visualizer & operator= (const Visualizer& texture) noexcept;

    Visualizer<T> copy (Global* glb, int* error) const;

    void set_alpha (float a);
    void draw (Global* glb, const AngDir2 & position, float scale = 1.0f);
    void draw_plain (Global* glb, const AngDir2 & position);

    friend ImageModifier;
    friend GlyphsSystem;
};

template class Visualizer<FIG_CONSTANT>;

/* This kind of Visualizer represents a tridimentional figures, posibly with uv mapping. */
/*
template <>
class Visualizer<D3FIG> {
  private: 
    struct Face {
      uint64_t nor;
      uint64_t pos[3];
      uint64_t map[3];
    };

    struct Info {
      std::vector<Dir3> vectors;
      std::vector<Dir3> normals;
      std::vector<Dir2> mapping;
      std::vector<Face> indeces;
    };

    ImageGPU texture;
    std::shared_ptr<Info> info;

  public:
    Visualizer () noexcept;
    Visualizer (std::vector<std::vector<Dir3>> points, std::vector<Dir3> normals) noexcept;
    Visualizer (Global* glb, std::string path, int* error, std::string img = "", bool uv_hiding = false) noexcept;
    Visualizer (Visualizer &&) noexcept;
    Visualizer & operator= (Visualizer &&) noexcept;
    ~Visualizer () = default;

    Visualizer<D3FIG> copy();

    void set_color (const SDL_Color& color);
    void set_texture (const ImageModifier& img);

    void rotate (const Dir3& rotation);
    void resize (float coef);

    void draw (Global*, const Dir3&) const;
    
    // special constructors
    static Visualizer prism (float base, float height, float depth);
    static Visualizer pyramid (float height, float base_rad, int base_vert);
};
*/
