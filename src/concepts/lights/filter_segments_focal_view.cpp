#include "../../../headers/concepts/lights.hpp"
#include "../../../headers/primitives/math.hpp"

#include <immintrin.h>
#include <cstdint>
#include <cmath>

MaskObjectList filter_segments_focal_view (
  DynamicalArena& darena,
  const MaskObjectList& segments,
  const Light& light
) {
  uint32_t size = 0;
  Dir2 light_pos = Dir2(light.position);
  SecondLevelElement line_dom = SecondLevelElement {
    .point1 = Dir2 (light.focal_line[0]),
    .point2 = Dir2 (light.focal_line[1]),
    .partition_offset = -1
  };
  MaskObject* ret = nullptr;
  MaskObject* ret_next = nullptr;
  MaskObject* iter = segments.obj; 
  while (iter != nullptr) {
    SecondLevelElement line_seg = SecondLevelElement {
      .point1 = Dir2 (iter->point1),
      .point2 = Dir2 (iter->point2),
      .partition_offset = -1
    };

  /*        000...00abc
   * where a says if the middle kiss is obfuscated, b represents
   * if the point1 of the segments is, and c if the point2 is.*/
    Dir2 lipstick_marks;
    int meet_cond = meeting_condition_for_obfuscating_by_point (
      line_dom, 
      line_seg, 
      light_pos, 
      lipstick_marks
    );
    if (lipstick_marks.x() < lipstick_marks.y())
      lipstick_marks.turn();

    Dir2 p1 = line_seg.point1;
    Dir2 p2 = line_seg.point2;
    Dir2 v = p2 - p1;
    switch (meet_cond) {
      case 0b111:
        break;
      case 0b110:
        p2 = v.madd(lipstick_marks.x(), p1);
        break;
      case 0b101:
        p1 = v.madd(lipstick_marks.y(), p1);
        break;
      case 0b100:
        p2 = v.madd(lipstick_marks.y(), p1);
        p1 = v.madd(lipstick_marks.x(), p1);
        break;
      case 0b010:
        p2 = v.madd(lipstick_marks.y(), p1);
        break;
      case 0b001:
        p1 = v.madd(lipstick_marks.x(), p1);
        break;
      default:
        iter = iter->next;
        continue;
    }
    
    if ((p1 - p2).modulo2() > 0.25f) {
      size++;
      MaskObject* aux = darena.alloc<MaskObject>();
      aux->point1.store(p1);
      aux->point2.store(p2);
      ret_next = (ret == nullptr ? ret : ret_next->next) = aux;
    }
    iter = iter->next;
  }

  if (ret != nullptr)
    ret_next->next = nullptr;

  return MaskObjectList {
    .obj = ret, 
    .size = size
  };
}
