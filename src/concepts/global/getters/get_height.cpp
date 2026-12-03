#include "../../../../headers/concepts/global.hpp"
#include <cstdint>

uint32_t Global::get_height() {
  return this->swap_chain_info.decided_extent.height;
}
