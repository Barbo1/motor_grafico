#include "../../../../headers/primitives/worst.hpp"

unsigned WordSet::size() { 
  return many_nodes (this->root);
}
