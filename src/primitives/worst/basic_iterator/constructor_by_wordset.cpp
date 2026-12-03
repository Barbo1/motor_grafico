#include "../../../../headers/primitives/worst.hpp"

WordSet::iterator::iterator (const WordSet & ws) {
  nodeWS tr = ws.root;
  _large_ = -1;
  _max_word_len_ = ws.max_word_len;
  _nodes_ = new nodeWS[ws.max_word_len];
  while (tr->son != nullptr && tr->finished == 0) {
    _nodes_[++_large_] = tr = tr->son;
  }
}
