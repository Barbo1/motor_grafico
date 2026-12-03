#include "../../../../headers/primitives/worst.hpp"

WordSet::WordSet (DynamicalArena* darena) {
  this->root = darena->alloc<WordSetNode>();
  this->darena = darena;
  this->root->finished = 0;
  this->root->son = this->root->sibling = nullptr;
  this->max_word_len = 0;
  this->global_index = 1;
}
