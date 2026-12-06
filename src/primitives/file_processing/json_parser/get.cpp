#include "../../../../headers/primitives/file_processing.hpp"
#include <bit>
  
uint8_t JSONParser::get_type () {
  return this->current_position.back()->type;
}

bool JSONParser::get_bool () {
  return this->current_position.back()->single_value;
}

double JSONParser::get_number () {
  return std::bit_cast<double>(
    this->current_position.back()->single_value
  );
}

std::u16string_view JSONParser::get_string () {
  return std::u16string_view(
    this->current_position.back()->str_value, 
    (std::size_t)this->current_position.back()->single_value
  );
}
