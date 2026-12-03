#include "../../../../../headers/concepts/visualizer.hpp"
#include "../../../../../headers/primitives/vectors.hpp"
#include <ranges>

void Visualizer<D3FIG>::draw (Global* glb, const Dir3 & position) const {
  auto transformed = this->info->vectors 
    | std::views::transform([&] (const Dir3& vec) { return Dir2(vec + position); });
  auto iterable = this->info->indeces 
    | std::views::filter([&] (const Face& face) { return this->info->normals[face.nor].z() > 0.0f; });
  for (auto& face: iterable) {
    print_triangle_t (
      glb,
      transformed[face.pos[0]],
      transformed[face.pos[1]],
      transformed[face.pos[2]],
      this->info->mapping[face.map[0]],
      this->info->mapping[face.map[1]],
      this->info->mapping[face.map[2]],
      this->texture
    );
  }
}
