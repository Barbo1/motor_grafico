#include "../../../../headers/primitives/worst.hpp"

void WordSet::delete_nodes (nodeWS node) {
  if (node != nullptr) {
    delete_nodes(node->sibling);
    delete_nodes(node->son);
    this->darena->free<WordSetNode>(node);
  }
}
