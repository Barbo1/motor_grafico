#include "../../../../headers/primitives/worst.hpp"
#include <cstdint>

[[nodiscard("Discarding node creation")]] nodeWS WordSet::create_node (
  char letter, 
  uint64_t curr_index,
  uint64_t* global_index, 
  nodeWS son, 
  nodeWS sibling
) {
  nodeWS node_new = darena->alloc<WordSetNode>();
  node_new->letter = letter;
  node_new->sibling = sibling;
  node_new->son = son;

  if (curr_index != 0) {
    uint64_t new_index = *global_index;
    *global_index = new_index + 1;
    node_new->finished = new_index;
  } else {
    node_new->finished = 0;
  }
  return node_new;
}
