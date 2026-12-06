#include "../../../../headers/primitives/file_processing.hpp"

void JSONParser::begin_reading () {
  this->current_position.clear();
  this->stack_positions.clear();
  this->current_position.push_back(this->root->next_level);
  this->stack_positions.push_back(this->root->next_level);
}

void JSONParser::push_current () {
  return;
}

void JSONParser::pop_top () {
  return;
}
