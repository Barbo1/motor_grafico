#include "../../../../headers/primitives/worst.hpp"

std::string WordSet::iterator::operator*() {
  std::string str(_large_+1, ' ');
  for (int i = 0; i <= _large_; i++) {
    str[i] = _nodes_[i]->letter;
  }
  return str;
}
