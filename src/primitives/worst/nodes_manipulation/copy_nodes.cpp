#include "../../../../headers/primitives/worst.hpp"
#include <cstdint>

[[nodiscard("Discarding node creation")]] nodeWS WordSet::copy_nodes (
  nodeWS node, 
  uint64_t* global_index, 
  bool first
) {
  if (node != nullptr) {
    return create_node (
      node->letter, 
      node->finished, 
      global_index,
      copy_nodes (node->son, global_index, false),
      (first ? nullptr : copy_nodes (node->sibling, global_index, false))
    );
  }
  return nullptr;
}
