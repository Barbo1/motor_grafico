#include "../../../../headers/primitives/worst.hpp"
#include <cstdint>

nodeWS WordSet::aux_great (nodeWS node, unsigned n, unsigned & top, uint64_t* global_index) {
  nodeWS sons_iter, res, res_prev = nullptr, res_f = nullptr;
  sons_iter = node->son;
  if (n == top) return copy_nodes(sons_iter, global_index, false);
  n++;
  while (sons_iter != nullptr) {
    res = aux_great(sons_iter, n, top, global_index);
    if (res != nullptr) {
      res_prev = 
        (res_f == nullptr ? res_f : res_prev->sibling) = 
          create_node (sons_iter->letter, 0, nullptr, res);
    }
    sons_iter = sons_iter->sibling;
  }
  return res_f;
}

WordSet WordSet::operator>(unsigned base_lenght) {
  WordSet ws(this->darena);
  ws.root->son = aux_great(this->root, 0, base_lenght, &ws.global_index);
  return ws;
}
