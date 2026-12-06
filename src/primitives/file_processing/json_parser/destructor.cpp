#include "../../../../headers/primitives/file_processing.hpp"

static void delete_nodes_json (JsonTreeNode* node, DynamicalArena* darena) {
  if (node != nullptr) {
    if (4 <= node->type)
      delete_nodes_json(node->next_level, darena);
    darena->free<JsonTreeNode>(node);
  }
}

JSONParser::~JSONParser () {
  delete_nodes_json(this->root, this->darena);
}
