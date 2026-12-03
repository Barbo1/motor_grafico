#include "../../../../headers/concepts/global.hpp"
#include <cstdint>

int32_t Global::new_index_image () {
  uint32_t res = this->image_index;
  this->image_index++;
  return res;
}
