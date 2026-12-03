#include "../../../../headers/primitives/worst.hpp"
#include <cstdint>
#include <utility>

uint64_t WordSet::is_word(const std::string & word) {
  int i = 0, n = word.length();
  nodeWS tr_father = this->root;
  nodeWS tr = tr_father->son;

  while (tr != nullptr && i < n) {
    if (tr->letter == word[i]) {
      i++;
      tr_father = std::exchange(tr, tr->son);
    } else {
      tr = tr->sibling;
    }
  }

  if (i == n) {
    return tr_father->finished;
  } else {
    return 0;
  }
}
