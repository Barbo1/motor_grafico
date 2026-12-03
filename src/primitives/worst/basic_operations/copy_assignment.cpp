#include "../../../../headers/primitives/worst.hpp"

WordSet & WordSet::operator= (const WordSet & tr) {
  if (&tr != this) {
    this->darena = tr.darena;
    this->max_word_len = tr.max_word_len;
    this->global_index = 1;

    this->root = darena->alloc<WordSetNode>();
    this->root->son = copy_nodes (tr.root->son, &this->global_index, true);
    this->root->finished = 0;
    this->root->sibling = nullptr;
  }
  return *this;
}
