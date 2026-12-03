#include "../../../../headers/primitives/file_processing.hpp"

uint64_t access_one_bit (const uint8_t* vec, uint64_t& pos) {
  uint64_t ret = vec[pos >> 3] & (1 << (pos & 7));
  pos++;
  return ret;
}
