#include "../../../../headers/primitives/worst.hpp"
#include <cstdint>

/* Return a copy of the nodes that leads to, or follow, a node in the n-height
 * that have a 'letter' character, counting n below the node passed by parameter.
 * */
nodeWS WordSet::aux_n_defined (nodeWS node, unsigned len, char & letter, unsigned char & n, uint64_t* global_index) { 
  if (node != nullptr) {
    if (len < n) {
      /* son_i iterate for the sons of the node, constructing the node if
         at least one son return a copied node(copied in the elseif) */
      nodeWS son_i = node->son, sons = nullptr, res, son_f = nullptr;
      while (son_i != nullptr) {
        res = aux_n_defined(son_i, len+1, letter, n, global_index);
        if (res != nullptr) {
          sons = 
            (sons != nullptr ? sons->sibling : son_f) = 
              res;
        }
        son_i = son_i->sibling;
      }
      if (son_f != nullptr) {
        return create_node (
          node->letter,
          0,
          nullptr,
          son_f,
          nullptr
        );
      }
    } else if (node->letter == letter) {
      return copy_nodes(node, global_index);
    }
  }
  return nullptr;
}

WordSet WordSet::n_defined(unsigned char position, char letter) {
  WordSet tr(this->darena);
  nodeWS res = aux_n_defined(this->root, 0, letter, position, &tr.global_index);
  if (res != nullptr) {
    darena->free<WordSetNode>(tr.root);
    tr.root = res;
  }
  return tr;
}
