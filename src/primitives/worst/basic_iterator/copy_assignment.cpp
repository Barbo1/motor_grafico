#include "../../../../headers/primitives/worst.hpp"

WordSet::iterator WordSet::iterator::operator= (const iterator & it) {
  _max_word_len_ = it._max_word_len_;
  _nodes_ = new nodeWS[it._max_word_len_];
  _large_ = it._large_;
  for (int i = 0; i <= _large_; i++) {
    _nodes_[i] = it._nodes_[i];
  }
  return *this;
}
