#include "../../../../headers/primitives/worst.hpp"
#include <utility>

int WordSet::aggregate_word (std::string_view word) {
  const std::size_t n = word.length();
  const char * str = word.data();
  const char * fin = str + n;

  if (0 < n) {
    nodeWS tr_father = this->root;
    nodeWS tr = tr_father->son;
    nodeWS tr_prev = nullptr;
    while (tr != nullptr && str < fin && tr->letter <= *str) {
      if (tr->letter < *str) {
        tr_prev = std::exchange(tr, tr->sibling);
      } else {
        tr_father = std::exchange(tr, tr->son);
        tr_prev = nullptr;
        str++;
      }
    }

    /* enter if the word were not found. */
    if (tr_father->finished == 0 || str < fin) {
      if (str < fin) {
        if (tr_prev == nullptr) {
          if (tr != nullptr && tr->letter > *str) {
            tr_father = 
              tr_father->son = create_node (
                *(str++), 
                0,
                nullptr,
                nullptr, 
                std::exchange(tr, nullptr)
              );
          }
        } else {
          if (tr == nullptr || tr->letter > *str) {
            tr = create_node (
              *(str++), 
              0,
              nullptr,
              nullptr, 
              tr
            );
            tr_father = tr_prev->sibling = std::exchange(tr, nullptr);
          }
        }
      }
      for (; str < fin; str++) {
        tr_father->son = 
          tr = create_node (
            *str, 
            0, 
            nullptr, 
            nullptr, 
            std::exchange(tr_father->son, tr)
          );
        tr_father = tr;
      }
      tr_father->finished = this->global_index++;
      this->max_word_len = std::max(this->max_word_len, n);
      return 0;
    } else {
      return -2;
    }
  } else {
    return -1;
  }
}
