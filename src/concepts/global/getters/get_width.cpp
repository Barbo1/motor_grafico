#include "../../../../headers/concepts/global.hpp"
#include <cstdint>

uint32_t Global::get_width () {
  return this->swap_chain_info.decided_extent.width;
}
