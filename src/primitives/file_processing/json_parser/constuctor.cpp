#include "../../../../headers/primitives/file_processing.hpp"
#include <cstdint>
#include <cstring>
#include <emmintrin.h>
#include <iostream>
#include <smmintrin.h>
#include <string>
#include <sys/types.h>

/*
class JSONParser {
  private:
    JsonTreeNode* root;
    std::vector<JsonTreeNode*> current_position;
    std::vector<JsonTreeNode*> stack_positions;
    WordSet methods;
    DynamicalArena* darena;

  public:
    JSONParser (std::string path, DynamicalArena* darena);
    ~JSONParser ();

    void push_current ();
    void pop_top ();
    void access_method (std::string method_name);
    void access_array (uint64_t index);

    uint8_t get_type ();
    bool get_bool ();
    uint64_t get_int ();
    double get_double ();
    float get_float ();xed with an optional minus sign, 
    std::string get_string ();
};
void print_m128i(__m128i v) {
    alignas(16) uint8_t bytes[16];
    _mm_store_si128(reinterpret_cast<__m128i*>(bytes), v);

    printf("as 16 bytes: ");
    for (int i = 0; i < 16; i++)
        printf("%02X ", bytes[i]);
    printf("\n");

    alignas(16) uint64_t qwords[2];
    _mm_store_si128(reinterpret_cast<__m128i*>(qwords), v);
    printf("as 2 qwords: 0x%016llX 0x%016llX\n",
           (unsigned long long)qwords[1], (unsigned long long)qwords[0]);
    // note: qwords[1] printed first so the 128-bit value reads left-to-right
}
*/

JSONParser::JSONParser (std::string path, DynamicalArena* darena, int* error) : methods(darena) {
  SequentialFileReader file_reader (path, error);
  if (*error < 0) {
    *error = -1;
    return;
  }

  this->darena = darena;
  this->root = darena->alloc<JsonTreeNode>();
  this->root->type = 7;
  this->root->next_level = nullptr;

  uint8_t curr_symbol = file_reader.read8();

  /*
    -> nulo     -> 0
    -> bool     -> 1
    -> numero   -> 2
    -> string   -> 3
    -> method   -> 4
    -> arreglo  -> 5
    -> objeto   -> 6
    -> root     -> 7
  */
  uint64_t aux_value, aux_value_2, searching_for, cond, node_type, node_value;
  uint8_t prev_char, curr_char;
  JsonTreeNode* aux_node;
  std::vector<JsonTreeNode*> nodes_to_curr;
  std::vector<char16_t> str;
  __m128i aux_vec_i32_1, aux_vec_i32_2;
  nodes_to_curr.push_back(this->root);
  while (!file_reader.finished()) {
    switch (curr_symbol) {
      // begin list.
      case '[':
        break;
      
      // end list.
      case ']':
        break;

      // begin object.
      case '{':
        break;

      // end object.
      case '}':
        break;

      // another element of the sequence.
      case ',':
        break;

      // string.
      case '"':
        aux_node = nodes_to_curr.back();
        aux_value_2 = aux_node->type;
        if (aux_value_2 < 4 || (aux_value_2 == 7 && aux_node->next_level != nullptr)) {
          *error = -1;
          return;
        }

        str.clear();
        str.reserve(50);
        prev_char = '"';
        while (!file_reader.finished() && ((curr_char = file_reader.read8()) != '"' || prev_char == '\\')) {
          if (curr_char != '\\' && prev_char != '\\') {
            str.push_back(curr_char);
          } else if (prev_char == '\\') {
            switch (curr_char) {
              case '"':
              case '/':
              case '\\':
                str.push_back(curr_char);
                break;
              case 'b':
                str.push_back(0x08);
                break;
              case 't':
                str.push_back(0x09);
                break;
              case 'f':
                str.push_back(0x0C);
                break;
              case 'n':
                str.push_back(0x0A);
                break;
              case 'r':
                str.push_back(0x0D);
                break;
              case 'u':
                searching_for = file_reader.read32();

                // calculate bounds.
                aux_value = ((searching_for + 0x06060606) & searching_for) & 0xF0F0F0F0;
                aux_value_2 = ((searching_for + 0x09090909) & (searching_for - 0x01010101)) & 0xF0F0F0F0;

                // calculate the mask for the differents posibilities.
                aux_vec_i32_1 = _mm_set1_epi32 (searching_for);
                aux_vec_i32_2 = _mm_cmpeq_epi8 (
                  _mm_xor_si128 (
                    _mm_set_epi32 (aux_value, aux_value, aux_value_2, aux_value_2),
                    _mm_set_epi32 (0x30303030, 0x30303030, 0x40404040, 0x60606060)
                  ), 
                  _mm_setzero_si128 ()
                );

                // calculate condition based in the mask
                aux_value = _mm_movemask_epi8(aux_vec_i32_2);
                aux_value |= aux_value >> 8;
                aux_value |= aux_value >> 4;
                if ((aux_value & 0b1111) == 0b1111) {
                  aux_vec_i32_2 = _mm_and_si128(
                    _mm_sub_epi8 (
                      aux_vec_i32_1,
                      _mm_set_epi32 (0x30303030, 0x30303030, 0x37373737, 0x57575757)
                    ), aux_vec_i32_2
                  );
                  aux_vec_i32_2 = _mm_or_si128(aux_vec_i32_2, _mm_srli_si128(aux_vec_i32_2, 8));
                  aux_vec_i32_2 = _mm_or_si128(aux_vec_i32_2, _mm_srli_si128(aux_vec_i32_2, 4));

                  uint32_t char_to_put = _mm_extract_epi32(aux_vec_i32_2, 0);
                  char_to_put = ((char_to_put & 0x0F000F00) >> 4) | (char_to_put & 0x000F000F);
                  char_to_put = ((char_to_put & 0x0FF0000) >> 8) | (char_to_put & 0xFF);
                  curr_char = static_cast<char16_t>(char_to_put);
                  str.push_back(curr_char);
                } else {
                  *error = -2;
                  return;
                }
                break;
              default:
                *error = -3;
                return;
            }
          }
          prev_char = curr_char;
        }

        aux_node = this->darena->alloc<JsonTreeNode>();
        aux_node->type = 3;
        node_value = str.size();
        aux_node->single_value = node_value;
        aux_node->str_value = new char16_t[node_value];
        memcpy(aux_node->str_value, str.data(), node_value * sizeof(char16_t));

        if (aux_value_2 > 3) {
          aux_node->next_level = nodes_to_curr.back()->next_level;
          nodes_to_curr.back()->next_level = aux_node;
        } else {
          aux_node->next_level = nullptr;
        }

        curr_symbol = file_reader.read8();

        break;

      // number.
      case '-': case '1': case '2': case '3': case '4':
      case '5': case '6': case '7': case '8': case '9':
        break;

      // false.
      case 'f':
        searching_for = 0x616C7365;
        node_type = 1;
        node_value = 0;
        cond = 0;
        goto JSON_STATIC_VALUE_PROCESSING;

      // true.
      case 't':
        searching_for = 0x727565;
        node_type = 1;
        node_value = 1;
        cond = 8;
        goto JSON_STATIC_VALUE_PROCESSING;

      // null.
      case 'n':
        searching_for = 0x756C6C;
        node_type = 0;
        node_value = 0;
        cond = 8;

        JSON_STATIC_VALUE_PROCESSING:
        aux_node = nodes_to_curr.back();
        aux_value_2 = aux_node->type;
        if (aux_value_2 < 4 || (aux_value_2 == 7 && aux_node->next_level != nullptr)) {
          *error = -4;
          return;
        }
        aux_value = file_reader.read32();
        if ((aux_value >> cond) != searching_for) {
          *error = -5;
          return;
        }

        if (cond) {
          curr_symbol = aux_value & 0xFF;
        } else {
          curr_symbol = file_reader.read8();
        }
        aux_node = this->darena->alloc<JsonTreeNode>();
        aux_node->type = node_type;
        aux_node->single_value = node_value;

        if (aux_value_2 > 3) {
          aux_node->next_level = nodes_to_curr.back()->next_level;
          nodes_to_curr.back()->next_level = aux_node;
        } else {
          aux_node->next_level = nullptr;
        }
        break;

      // space character.
      case '\t':
      case '\r':
      case '\n':
      case ' ':
        curr_symbol = file_reader.read8();
        break;

      default:
        *error = -6;
        return;
    }
  }
  *error = nodes_to_curr.size() != 1 ? -7 : 0;
}

