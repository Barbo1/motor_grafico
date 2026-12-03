#include "../../../../headers/primitives/worst.hpp"

WordSet::~WordSet () {
  delete_nodes(this->root);
}
