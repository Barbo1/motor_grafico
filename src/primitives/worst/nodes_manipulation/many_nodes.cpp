#include "../../../../headers/primitives/worst.hpp"

unsigned WordSet::many_nodes(nodeWS node) {
  if (node != nullptr) {
    return many_nodes(node->sibling) + many_nodes(node->son) + 1;
  } else {
    return 0;
  }
}
