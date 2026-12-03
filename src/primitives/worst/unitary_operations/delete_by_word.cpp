#include "../../../../headers/primitives/worst.hpp"
#include <utility>

int WordSet::delete_word (const std::string & word) {
  std::size_t n = word.length ();
  const char * str = word.data ();
  const char * fin = str + n;
  int i = -1;
  nodeWS * data = new nodeWS[n];
  nodeWS tr_father = this->root;
  nodeWS tr = tr_father->son;

  if (0 < n) {

    /* search a word to delete.
     * */
    while (tr != nullptr && str < fin) {
      if (tr->letter == *str) { 
        data[++i] = tr_father;
        tr_father = std::exchange(tr, tr->son);
        str++;
      } else {
        tr = tr->sibling;
      }
    }

    /* delete the finded word.
     * */
    if (tr_father->finished != 0 && str == fin) {
      tr_father->finished = 0;
      tr = std::exchange (tr_father, data[i--]);
      while (
        i > -1 && tr->finished == 0 && 
        tr->son == nullptr && tr->sibling == nullptr && tr_father->son == tr
      ) {
        tr_father->son = nullptr;
        darena->free<WordSetNode>(tr);
        tr = std::exchange(tr_father, data[i--]);
      }

      if (tr->son == nullptr && tr->finished == 0) {
        if (tr_father->son == tr) {
          tr_father->son = tr->sibling;
        } else {
          tr_father = tr_father->son;
          while (tr_father->sibling != tr) {
            tr_father = tr_father->sibling;
          }
          tr_father->sibling = tr->sibling;
        }
        darena->free<WordSetNode>(tr);
      }

      delete [] data;
      return 0;
    } else {
      delete [] data;
      return -2;
    }
  } else {
    delete [] data;
    return -1;
  }
}
