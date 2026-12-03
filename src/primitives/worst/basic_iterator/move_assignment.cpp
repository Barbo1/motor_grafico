#include "../../../../headers/primitives/worst.hpp"
#include <utility>

WordSet::iterator WordSet::iterator::operator= (iterator && it) {
  _max_word_len_ = std::exchange(it._max_word_len_, 0);
  _large_ = std::exchange(it._large_, -1);
  _nodes_ = std::exchange(it._nodes_, nullptr);
  return *this;
}
