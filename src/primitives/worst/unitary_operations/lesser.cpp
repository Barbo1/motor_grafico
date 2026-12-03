#include "../../../../headers/primitives/worst.hpp"
#include <cstdint>

nodeWS WordSet::aux_less(nodeWS node, unsigned n, unsigned & top, uint64_t* global_index) {
  nodeWS sons_iter, res, res_prev = nullptr, res_f = nullptr;
  sons_iter = node->son;
  if (n++ < top) {
    while (sons_iter != nullptr) {
      res = aux_less(sons_iter, n, top, global_index);
      if (res != nullptr) res_prev = (res_f == nullptr ? res_f : res_prev->sibling) = res;
      sons_iter = sons_iter->sibling;
    }
    if (res_f != nullptr || node->finished) {
      return create_node (node->letter, node->finished, global_index, res_f);
    } else {
      return nullptr;
    }
  }
  return nullptr;
}

WordSet WordSet::operator<(unsigned top_lenght) {
  WordSet ws(this->darena);
  ws.root->son = aux_less(this->root, 0, top_lenght, &ws.global_index);
  return ws;
}
