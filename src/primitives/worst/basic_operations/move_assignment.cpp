#include "../../../../headers/primitives/worst.hpp"
#include <utility>

WordSet & WordSet::operator=(WordSet && tr) noexcept {
  if (&tr != this) {
    this->darena = tr.darena;
    this->global_index = std::exchange(tr.global_index, 1);
    this->max_word_len = std::exchange(tr.max_word_len, 0);

    this->root = darena->alloc<WordSetNode>();
    this->root->finished = 0;
    this->root->son = tr.root->son;
    this->root->sibling = nullptr;
    tr.root->son = nullptr;
  }
  return *this;
}
