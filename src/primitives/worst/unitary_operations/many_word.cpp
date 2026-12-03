#include "../../../../headers/primitives/worst.hpp"

unsigned WordSet::aux_many_word (nodeWS node) {
  if (node != nullptr) {
    return 
      (node->finished > 0 ? 1 : 0) + 
      aux_many_word(node->sibling) + 
      aux_many_word(node->son);
  } else {
    return 0;
  }
}

unsigned WordSet::many_word() { 
  return aux_many_word (this->root);
}
